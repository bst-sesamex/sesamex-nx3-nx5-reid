"""ReID (FastReID BoT-R50, Market-1501) pair-matching demo with PyBSNN.

Usage (on board): python3 pybsnn_demo.py [model_dir] [image1] [image2] [output.jpg]
Default model: ../../model/<chip>/resnet50-bot-reid-<chip> (auto-detected: a1000 or c1200)
Preprocess: resize to 128x256 (W x H, bicubic), BGR->RGB, (x - mean) / std, int8 quantize with the input
scale from the model .meta (same as the C++ runtime). Output: 2048-d embedding; the pair score is the
cosine distance (1 - cos), <= THRESHOLD means the same person.
Also usable as a module: ReidDemo(model_dir).embed(img) -> float32 [2048].
"""
import glob
import json
import os
import sys
import time

import cv2
import numpy as np
from pybsnn import BSNNLite

MEAN = np.array([123.675, 116.28, 103.53], dtype=np.float32)  # RGB, 0-255
STD = np.array([58.395, 57.12, 57.375], dtype=np.float32)
WIDTH, HEIGHT = 128, 256
THRESHOLD = 0.625  # cosine distance, see evaluator/README.md


def read_meta_scales(model_dir):
    meta = glob.glob(os.path.join(model_dir, "*.meta"))
    if not meta:
        raise FileNotFoundError(f"no .meta in {model_dir}")
    with open(meta[0], "r", encoding="utf-8") as f:
        info = json.load(f)
    t_in, t_out = info["in_tensors"]["tensor_0"], info["out_tensors"]["tensor_0"]
    if t_in["dtype"] != "INT8" or t_in["dorder"] != "WHD":
        raise RuntimeError(f"unexpected input tensor: {t_in['dtype']} {t_in['dorder']}")
    return float(t_in["dequant_scale"][0]), float(t_out["dequant_scale"][0])


def build_lut(scale):
    """uint8 pixel -> int8 code per RGB channel, same rounding as C++ floor(x/s+0.5)."""
    v = np.arange(256, dtype=np.float32)[None, :]
    x = (v - MEAN[:, None]) / STD[:, None]
    q = np.clip(np.floor(x / scale + 0.5), -128, 127).astype(np.int8)
    return q.view(np.uint8)  # [3, 256]


class ReidDemo:
    def __init__(self, model_dir):
        self.model = BSNNLite(model_dir)
        in_scale, self.out_scale = read_meta_scales(model_dir)
        self.lut = build_lut(in_scale)

    def preprocess(self, img):
        resized = cv2.resize(img, (WIDTH, HEIGHT), interpolation=cv2.INTER_CUBIC)
        rgb = resized[:, :, ::-1]
        planes = [self.lut[c][rgb[:, :, c]] for c in range(3)]  # planar WHD
        return np.ascontiguousarray(np.stack(planes, 0)).reshape(-1)

    def embed(self, img):
        out = self.model.inference([self.preprocess(img)])
        return np.asarray(out[0], dtype=np.float32).reshape(-1)[:2048]

    @staticmethod
    def cosine_distance(a, b):
        return float(1.0 - np.dot(a, b) / (np.linalg.norm(a) * np.linalg.norm(b) + 1e-12))

    def run(self, path1, path2, output_path):
        imgs = [cv2.imread(p) for p in (path1, path2)]
        if any(i is None for i in imgs):
            raise FileNotFoundError(f"Failed to read {path1} / {path2}")
        self.embed(imgs[0])  # warm-up
        t0 = time.perf_counter()
        f1 = self.embed(imgs[0])
        infer_ms = (time.perf_counter() - t0) * 1000.0
        f2 = self.embed(imgs[1])
        dist = self.cosine_distance(f1, f2)
        same = dist <= THRESHOLD
        canvas = cv2.copyMakeBorder(np.hstack([cv2.resize(i, (WIDTH, HEIGHT)) for i in imgs]), 60, 0, 0, 0,
                                    cv2.BORDER_CONSTANT, value=(0, 0, 0))
        cv2.putText(canvas, f"cos dist {dist:.3f} (thr {THRESHOLD:.3f})", (8, 22),
                    cv2.FONT_HERSHEY_SIMPLEX, 0.55, (0, 255, 0), 2)
        cv2.putText(canvas, "SAME person" if same else "DIFFERENT person", (8, 48),
                    cv2.FONT_HERSHEY_SIMPLEX, 0.6, (0, 255, 0) if same else (0, 0, 255), 2)
        cv2.imwrite(output_path, canvas)
        print(f"feature_dim: {f1.size}")
        print(f"cosine_distance: {dist:.4f} (threshold {THRESHOLD}) -> match: {same}")
        print(f"inference (embedding of image1, incl. pre/post): {infer_ms:.2f} ms -> {output_path}")
        return dist


def detect_chip():
    """自动检测板端芯片型号（a1000 或 c1200）。"""
    for path in ("/proc/device-tree/model", "/proc/device-tree/compatible", "/etc/os-release"):
        try:
            with open(path, "rb") as f:
                text = f.read().decode("utf-8", errors="ignore").lower()
            if "a1000" in text:
                return "a1000"
            if "c1200" in text:
                return "c1200"
        except OSError:
            pass
    return "c1200"


if __name__ == "__main__":
    here = os.path.dirname(os.path.abspath(__file__))
    root = os.path.join(here, "../..")
    chip = detect_chip()
    model_dir = sys.argv[1] if len(sys.argv) > 1 else os.path.join(root, f"model/{chip}/resnet50-bot-reid-{chip}")
    img1 = sys.argv[2] if len(sys.argv) > 2 else os.path.join(root, "test_data/-1_c1s1_001351_04.jpg")
    img2 = sys.argv[3] if len(sys.argv) > 3 else os.path.join(root, "test_data/-1_c1s1_001376_05.jpg")
    out = sys.argv[4] if len(sys.argv) > 4 else os.path.join(here, "pybsnn_result.jpg")
    ReidDemo(model_dir).run(img1, img2, out)
