[English](./README.md) | 简体中文

# 行人重识别（ReID）

适用平台为 **NX-3000-D008-M** 和 **NX-5000-D016-M**。

行人重识别（ReID）特征提取模型系列，覆盖 Torchreid（`MobileNetV2`、`OSNet x1.0`、`ResNet-50`）与 Strong Baseline BoT（`ResNet-50 BoT`），256x128 RGB 输入。模型由 BSTNNX 8.3.1 为这两个平台编译。本仓库提供编译后的模型包、Python 与 C++ 示例、转换配置和测试报告。

## 概述

- **任务**：行人重识别
- **论文 / 参考**：https://arxiv.org/abs/1905.00953
- **上游实现**：[KaiyangZhou/deep-person-reid & michuanhaohao/reid-strong-baseline](https://github.com/KaiyangZhou/deep-person-reid)
- **工具链**：BSTNNX 8.3.1 (`8.3.1-de1720ad`)
- **板端运行时**：libbsnnrt 0.13.0

训练代码不包含在本仓库中。

### 部署说明

- 输入：256x128（高×宽）RGB 行人裁剪图像。
- 输出：外观特征向量（OSNet 512 维、MobileNetV2 1280 维、ResNet-50 / ResNet-50 BoT 2048 维），L2 归一化与余弦检索在 CPU 上完成。

## 支持的模型

| 模型 | 任务 | 输入 | 段数 | NX-3000-D008-M (FPS) | NX-5000-D016-M (FPS) |
|-|-|-|-:|-:|-:|
| `reid-mobilenetv2` | 行人重识别 | 1x3x256x128 | 1 | [1474.80](benchmarks/a1000/mobilenetv2-a1000/reid.md) | [2169.86](benchmarks/c1200/mobilenetv2-c1200/reid.md) |
| `reid-osnet` | 行人重识别 | 1x3x256x128 | 1 | [250.17](benchmarks/a1000/osnet-a1000/reid.md) | [376.53](benchmarks/c1200/osnet-c1200/reid.md) |
| `reid-resnet50` | 行人重识别 | 1x3x256x128 | 1 | [300.78](benchmarks/a1000/resnet50-a1000/reid.md) | [514.28](benchmarks/c1200/resnet50-c1200/reid.md) |
| `resnet50-bot-reid` | 行人重识别 | 1x3x256x128 | 1 | [143.48](benchmarks/a1000/resnet50-bot-reid-a1000/reid.md) | [208.59](benchmarks/c1200/resnet50-bot-reid-c1200/reid.md) |

每个模型包使用随机输入，batch 为 1。首次预热后，在板端用单调时钟仅测量 `bsnn_run` 和 `bsnn_wait`，不计输入复制、显式内存同步及 CPU 前后处理。每轮执行 N 次并计算平均时延，取 3 轮平均时延的中位数。折算 FPS 为 1000 除以时延（毫秒）。单包速率采用工具未舍入的时延换算，分段合计采用报告中各段的毫秒值。稳定性测试独立计数。 [测试方法](./evaluator/README_cn.md)

## 评测范围

本页列出板端推理性能。如需评估检索精度，请在 Market-1501 上单独计算 Rank-1 和 mAP。测速方法见[评测说明](./evaluator/README_cn.md)。

## 模型包

| 平台 | 模型 | 包目录（按执行顺序） | 大小 | 编译配置 | 测试报告 |
|-|-|-|-:|-|-|
| NX-3000-D008-M | `reid-mobilenetv2` | `mobilenetv2-a1000` | 3.1 MiB | [1](conversion/configs/a1000/mobilenetv2-a1000/reid.yaml) | [1](benchmarks/a1000/mobilenetv2-a1000/reid.md) |
| NX-5000-D016-M | `reid-mobilenetv2` | `mobilenetv2-c1200` | 3.1 MiB | [1](conversion/configs/c1200/mobilenetv2-c1200/reid.yaml) | [1](benchmarks/c1200/mobilenetv2-c1200/reid.md) |
| NX-3000-D008-M | `reid-osnet` | `osnet-a1000` | 3.1 MiB | [1](conversion/configs/a1000/osnet-a1000/reid.yaml) | [1](benchmarks/a1000/osnet-a1000/reid.md) |
| NX-5000-D016-M | `reid-osnet` | `osnet-c1200` | 3.1 MiB | [1](conversion/configs/c1200/osnet-c1200/reid.yaml) | [1](benchmarks/c1200/osnet-c1200/reid.md) |
| NX-3000-D008-M | `reid-resnet50` | `resnet50-a1000` | 22.6 MiB | [1](conversion/configs/a1000/resnet50-a1000/reid.yaml) | [1](benchmarks/a1000/resnet50-a1000/reid.md) |
| NX-5000-D016-M | `reid-resnet50` | `resnet50-c1200` | 22.6 MiB | [1](conversion/configs/c1200/resnet50-c1200/reid.yaml) | [1](benchmarks/c1200/resnet50-c1200/reid.md) |
| NX-3000-D008-M | `resnet50-bot-reid` | `resnet50-bot-reid-a1000` | 30.9 MiB | [1](conversion/configs/a1000/resnet50-bot-reid-a1000/reid.yaml) | [1](benchmarks/a1000/resnet50-bot-reid-a1000/reid.md) |
| NX-5000-D016-M | `resnet50-bot-reid` | `resnet50-bot-reid-c1200` | 30.9 MiB | [1](conversion/configs/c1200/resnet50-bot-reid-c1200/reid.yaml) | [1](benchmarks/c1200/resnet50-bot-reid-c1200/reid.md) |

模型包在本仓库 `model/<芯片>/<包目录>/` 下，克隆后可直接在板端使用。执行 `sh tools/verify.sh --chip <芯片> <模型>` 按 `manifest.yaml` 校验每个文件的 SHA256。

## 目录结构

```text
.
├── README.md / README_cn.md
├── LICENSE                                # MIT 许可
├── manifest.yaml                          # 模型索引与逐文件 SHA256
├── model/<chip>/<package>/                # 编译后的模型包
├── conversion/                            # 浮点资产与编译配置
├── benchmarks/<chip>/<package>/<task>.md  # 逐包测试报告
├── runtime/{common,cpp*,python}/          # Python 与 C++ 示例、公共头文件
├── evaluator/                             # 性能与精度评测说明
├── test_data/                             # 示例输入与参考输出
└── tools/                                 # zoo.py、校验 / 运行 / 测速脚本、bsnn_bench
```

## 快速开始

板端需要：libbsnnrt 0.13.0 与 PyBSNN，Python 3 及 numpy、opencv-python、PyYAML，C++ 示例需要 g++ / CMake。

在板端执行 `python3 -c "import pybsnn"` 检查依赖。若未安装，请从目标板系统镜像配套的 SDK 发布包获取匹配 Python ABI 和 libbsnnrt 的 wheel，复制到板端后执行以下命令。仓库不含 wheel。

```bash
read -r -p "PyBSNN wheel path: " PYBSNN_WHEEL
sh tools/install_pybsnn.sh "$PYBSNN_WHEEL"
```

```bash
# 板端，在仓库根目录执行（在 NX-3000-D008-M 平台上使用 --chip a1000）
python3 tools/zoo.py list
sh tools/verify.sh --chip c1200 reid-osnet
sh tools/run.sh reid-osnet --chip c1200
sh tools/benchmark.sh reid-osnet --chip c1200

# Python 示例（PyBSNN）
(cd runtime/python && python3 pybsnn_demo.py)

# C++ 示例（板端原生编译）
sh tools/build.sh
(cd runtime/cpp && bash run_demo.sh)
```

自行编译模型请参考 [conversion/README_cn.md](./conversion/README_cn.md)。

## 许可

本仓库中的代码与文档遵循 MIT 许可，见 [LICENSE](./LICENSE)。

模型衍生自以下第三方项目与数据集，使用和分发编译后的模型同样须遵守其对应许可：

| 组件 | 来源 | 许可 |
|-|-|-|
| Torchreid models (MobileNetV2 / OSNet / ResNet-50) | [KaiyangZhou/deep-person-reid](https://github.com/KaiyangZhou/deep-person-reid) | MIT |
| ResNet-50 BoT model | [michuanhaohao/reid-strong-baseline](https://github.com/michuanhaohao/reid-strong-baseline) | MIT |
