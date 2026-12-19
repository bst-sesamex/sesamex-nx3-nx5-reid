English | [简体中文](./README_cn.md)

# Person Re-Identification (ReID) Model Conversion

The packages under `model/` are compiled from the configs under `configs/` with BSTNNX 8.3.1 (`bstnnx_run`, compiler `8.3.1-de1720ad`). Training code is not part of this repository.

## Steps

1. **Float ONNX**: Float ONNX models used by the published packages are placed under `assets/` and referenced by `model_path` in each config.
2. **Calibration data**: Calibration datasets are not bundled; prepare the folder referenced by `input_data_set_path` in the target YAML.
3. **Compile**　Run the following commands from the repository root on a host with BSTNNX 8.3.1.

```bash
cd conversion
bstnnx_run --config configs/c1200/mobilenetv2-c1200/reid.yaml
```

4. **Verify the output**　Test the new package in a separate directory. Keep the distributed files and checksums intact. When publishing a new version, update the packages, configs, checksum records and test reports together.

## Compile configs

| Platform | Package | Config | Float model (`model_path`) | Included | Calibration input |
|-|-|-|-|-|-|
| NX-3000-D008-M | `mobilenetv2-a1000` | [configs/a1000/mobilenetv2-a1000/reid.yaml](configs/a1000/mobilenetv2-a1000/reid.yaml) | `./assets/mobilenetv2/mobilenetv2_x1_0_1dot0_market.pth.onnx` | Yes | `./calibration_images/mobilenetv2` |
| NX-5000-D016-M | `mobilenetv2-c1200` | [configs/c1200/mobilenetv2-c1200/reid.yaml](configs/c1200/mobilenetv2-c1200/reid.yaml) | `./assets/mobilenetv2/mobilenetv2_x1_0_1dot0_market.pth.onnx` | Yes | `./calibration_images/mobilenetv2` |
| NX-3000-D008-M | `osnet-a1000` | [configs/a1000/osnet-a1000/reid.yaml](configs/a1000/osnet-a1000/reid.yaml) | `./assets/osnet/osnet_x1_0_market_256x128_amsgrad_ep150_stp60_lr0.0015_b64_fb10_softmax_labelsmooth_flip.onnx` | Yes | `./calibration_images/osnet` |
| NX-5000-D016-M | `osnet-c1200` | [configs/c1200/osnet-c1200/reid.yaml](configs/c1200/osnet-c1200/reid.yaml) | `./assets/osnet/osnet_x1_0_market_256x128_amsgrad_ep150_stp60_lr0.0015_b64_fb10_softmax_labelsmooth_flip.onnx` | Yes | `./calibration_images/osnet` |
| NX-3000-D008-M | `resnet50-a1000` | [configs/a1000/resnet50-a1000/reid.yaml](configs/a1000/resnet50-a1000/reid.yaml) | `./assets/resnet50/resnet50_market_xent.pth.onnx` | Yes | `./calibration_images/resnet50` |
| NX-5000-D016-M | `resnet50-c1200` | [configs/c1200/resnet50-c1200/reid.yaml](configs/c1200/resnet50-c1200/reid.yaml) | `./assets/resnet50/resnet50_market_xent.pth.onnx` | Yes | `./calibration_images/resnet50` |
| NX-3000-D008-M | `resnet50-bot-reid-a1000` | [configs/a1000/resnet50-bot-reid-a1000/reid.yaml](configs/a1000/resnet50-bot-reid-a1000/reid.yaml) | `./assets/resnet50-bot-reid/resnet50-bot-reid.onnx` | Yes | `./calibration_npy/resnet50-bot-reid` |
| NX-5000-D016-M | `resnet50-bot-reid-c1200` | [configs/c1200/resnet50-bot-reid-c1200/reid.yaml](configs/c1200/resnet50-bot-reid-c1200/reid.yaml) | `./assets/resnet50-bot-reid/resnet50-bot-reid.onnx` | Yes | `./calibration_npy/resnet50-bot-reid` |
