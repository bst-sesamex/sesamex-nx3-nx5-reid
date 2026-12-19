English | [简体中文](./README_cn.md)

# Person Re-Identification (ReID)

Supported platforms: **NX-3000-D008-M** and **NX-5000-D016-M**.

Person Re-Identification embedding extractors covering Torchreid (`MobileNetV2`, `OSNet x1.0`, `ResNet-50`) and Strong Baseline BoT (`ResNet-50 BoT`), 256x128 RGB input. Models are compiled with BSTNNX 8.3.1 for both platforms. This repository provides the compiled packages, Python and C++ samples, conversion configs and test reports.

## Overview

- **Task**: Person re-identification
- **Paper / Reference**: https://arxiv.org/abs/1905.00953
- **Upstream**: [KaiyangZhou/deep-person-reid & michuanhaohao/reid-strong-baseline](https://github.com/KaiyangZhou/deep-person-reid)
- **Toolchain**: BSTNNX 8.3.1 (`8.3.1-de1720ad`)
- **Board runtime**: libbsnnrt 0.13.0

Training code is not part of this repository.

### Deployment notes

- Input: 256x128 (HxW) RGB pedestrian crop.
- Output: L2-normalized appearance feature vector (`512`-dim for OSNet, `1280`-dim for MobileNetV2, `2048`-dim for ResNet-50 / ResNet-50 BoT).

## Supported models

| Model | Task | Input | Parts | NX-3000-D008-M (FPS) | NX-5000-D016-M (FPS) |
|-|-|-|-:|-:|-:|
| `reid-mobilenetv2` | Person re-identification | 1x3x256x128 | 1 | [1474.80](benchmarks/a1000/mobilenetv2-a1000/reid.md) | [2169.86](benchmarks/c1200/mobilenetv2-c1200/reid.md) |
| `reid-osnet` | Person re-identification | 1x3x256x128 | 1 | [250.17](benchmarks/a1000/osnet-a1000/reid.md) | [376.53](benchmarks/c1200/osnet-c1200/reid.md) |
| `reid-resnet50` | Person re-identification | 1x3x256x128 | 1 | [300.78](benchmarks/a1000/resnet50-a1000/reid.md) | [514.28](benchmarks/c1200/resnet50-c1200/reid.md) |
| `resnet50-bot-reid` | Person re-identification | 1x3x256x128 | 1 | [143.48](benchmarks/a1000/resnet50-bot-reid-a1000/reid.md) | [208.59](benchmarks/c1200/resnet50-bot-reid-c1200/reid.md) |

Each package runs with random inputs and batch size 1. After one warm-up, a monotonic clock on the board measures only `bsnn_run` and `bsnn_wait`. Input copies, explicit memory synchronization and CPU pre- and post-processing are excluded. Each of three rounds averages N calls. The reported latency is the median of the three round means. Equivalent FPS is 1000 divided by latency in milliseconds. Single-package rates use the unrounded latency. Split-model sums use the displayed millisecond values. Stability is measured separately. [Method](./evaluator/README.md)

## Evaluation scope

This page reports on-board inference performance. For retrieval accuracy, evaluate Rank-1 and mAP separately on Market-1501. See the [evaluation guide](./evaluator/README.md) for the timing method.

## Model packages

| Platform | Model | Package directories (execution order) | Size | Config | Report |
|-|-|-|-:|-|-|
| NX-3000-D008-M | `reid-mobilenetv2` | `mobilenetv2-a1000` | 3.1 MiB | [1](conversion/configs/a1000/mobilenetv2-a1000/reid.yaml) | [1](benchmarks/a1000/mobilenetv2-a1000/reid.md) |
| NX-5000-D016-M | `reid-mobilenetv2` | `mobilenetv2-c1200` | 3.1 MiB | [1](conversion/configs/c1200/mobilenetv2-c1200/reid.yaml) | [1](benchmarks/c1200/mobilenetv2-c1200/reid.md) |
| NX-3000-D008-M | `reid-osnet` | `osnet-a1000` | 3.1 MiB | [1](conversion/configs/a1000/osnet-a1000/reid.yaml) | [1](benchmarks/a1000/osnet-a1000/reid.md) |
| NX-5000-D016-M | `reid-osnet` | `osnet-c1200` | 3.1 MiB | [1](conversion/configs/c1200/osnet-c1200/reid.yaml) | [1](benchmarks/c1200/osnet-c1200/reid.md) |
| NX-3000-D008-M | `reid-resnet50` | `resnet50-a1000` | 22.6 MiB | [1](conversion/configs/a1000/resnet50-a1000/reid.yaml) | [1](benchmarks/a1000/resnet50-a1000/reid.md) |
| NX-5000-D016-M | `reid-resnet50` | `resnet50-c1200` | 22.6 MiB | [1](conversion/configs/c1200/resnet50-c1200/reid.yaml) | [1](benchmarks/c1200/resnet50-c1200/reid.md) |
| NX-3000-D008-M | `resnet50-bot-reid` | `resnet50-bot-reid-a1000` | 30.9 MiB | [1](conversion/configs/a1000/resnet50-bot-reid-a1000/reid.yaml) | [1](benchmarks/a1000/resnet50-bot-reid-a1000/reid.md) |
| NX-5000-D016-M | `resnet50-bot-reid` | `resnet50-bot-reid-c1200` | 30.9 MiB | [1](conversion/configs/c1200/resnet50-bot-reid-c1200/reid.yaml) | [1](benchmarks/c1200/resnet50-bot-reid-c1200/reid.md) |

The model packages are stored in this repository under `model/<chip>/<package>/` and can be used on the board right after cloning. Run `sh tools/verify.sh --chip <chip> <model>` to check every file against the SHA256 in `manifest.yaml`.

## Layout

```text
.
├── README.md / README_cn.md
├── LICENSE                                # MIT
├── manifest.yaml                          # model index and per-file SHA256
├── model/<chip>/<package>/                # compiled model packages
├── conversion/                            # export assets and compile configs
├── benchmarks/<chip>/<package>/<task>.md  # per-package test report
├── runtime/{common,cpp*,python}/          # Python and C++ samples, shared headers
├── evaluator/                             # benchmark and accuracy instructions
├── test_data/                             # sample inputs and reference outputs
└── tools/                                 # zoo.py, verify / run / benchmark scripts, bsnn_bench
```

## Quick start

Requirements on the board: libbsnnrt 0.13.0 with PyBSNN, Python 3 with numpy, opencv-python and PyYAML, and g++ / CMake for the C++ sample.

Check the board installation with `python3 -c "import pybsnn"`. To install PyBSNN, obtain a wheel matching the board image, Python ABI and libbsnnrt from the corresponding SDK release. Copy it to the board. The repository does not include a wheel.

```bash
read -r -p "PyBSNN wheel path: " PYBSNN_WHEEL
sh tools/install_pybsnn.sh "$PYBSNN_WHEEL"
```

```bash
# On the board, from the repository root (use --chip a1000 on NX-3000-D008-M where supported)
python3 tools/zoo.py list
sh tools/verify.sh --chip c1200 reid-osnet
sh tools/run.sh reid-osnet --chip c1200
sh tools/benchmark.sh reid-osnet --chip c1200

# Python sample (PyBSNN)
(cd runtime/python && python3 pybsnn_demo.py)

# C++ sample (native build on the board)
sh tools/build.sh
(cd runtime/cpp && bash run_demo.sh)
```

To compile the models yourself, see [conversion/README.md](./conversion/README.md).

## License

The code and documentation in this repository are licensed under the MIT License, see [LICENSE](./LICENSE).

The models are derived from the third-party projects and datasets below. Use and redistribution of the compiled models must also follow their licenses:

| Component | Source | License |
|-|-|-|
| Torchreid models (MobileNetV2 / OSNet / ResNet-50) | [KaiyangZhou/deep-person-reid](https://github.com/KaiyangZhou/deep-person-reid) | MIT |
| ResNet-50 BoT model | [michuanhaohao/reid-strong-baseline](https://github.com/michuanhaohao/reid-strong-baseline) | MIT |
