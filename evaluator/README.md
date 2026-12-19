English | [简体中文](./README_cn.md)

# Person Re-Identification (ReID) Evaluation

This document describes how the benchmark and accuracy figures in this repository are measured.

## Requirements

- Board: NX-3000-D008-M or NX-5000-D016-M with libbsnnrt `0.13.0` and PyBSNN.
- Model packages under `model/<chip>/` verified by `sh tools/verify.sh --chip <chip>`.

## NPU inference benchmark

2026-12-18 · libbsnnrt 0.13.0 · firmware master-v8.0.0 · automatic engine selection.

| Board | System | Kernel | bstnpu driver |
|---|---|---|---|
| NX-3000-D008-M | 2.1.0_20261117-001338_371859 | 5.10.59+2.0.0-rt52 | 0.1.5 |
| NX-5000-D016-M | V2.1.1_20261210-224245_391612 | 6.1.64-rt17 | 0.2.3 |

Each package runs with random inputs and batch size 1. After one warm-up, a monotonic clock on the board measures only `bsnn_run` and `bsnn_wait`. Input copies, explicit memory synchronization and CPU pre- and post-processing are excluded. Each of three rounds averages N calls. The reported latency is the median of the three round means. Equivalent FPS is 1000 divided by latency in milliseconds.

An independent two-call probe sets N to 50 below 15 ms, 20 from 15 to under 80 ms, 8 from 80 to under 300 ms, or 3 at 300 ms and above. Single-package rates use unrounded latency. Split estimates add the reported millisecond values. A separate stability test runs for at least five seconds and counts calls by completion status. Numbered links lead to the reports. Timing does not verify accuracy.

| Model | Packages | NX-3000-D008-M (ms / FPS) | NX-5000-D016-M (ms / FPS) |
|---|---:|---:|---:|
| `reid-mobilenetv2` | 1 | 0.678 / 1474.80 ([1](../benchmarks/a1000/mobilenetv2-a1000/reid.md)) | 0.461 / 2169.86 ([1](../benchmarks/c1200/mobilenetv2-c1200/reid.md)) |
| `reid-osnet` | 1 | 3.997 / 250.17 ([1](../benchmarks/a1000/osnet-a1000/reid.md)) | 2.656 / 376.53 ([1](../benchmarks/c1200/osnet-c1200/reid.md)) |
| `reid-resnet50` | 1 | 3.325 / 300.78 ([1](../benchmarks/a1000/resnet50-a1000/reid.md)) | 1.944 / 514.28 ([1](../benchmarks/c1200/resnet50-c1200/reid.md)) |
| `resnet50-bot-reid` | 1 | 6.970 / 143.48 ([1](../benchmarks/a1000/resnet50-bot-reid-a1000/reid.md)) | 4.794 / 208.59 ([1](../benchmarks/c1200/resnet50-bot-reid-c1200/reid.md)) |

### Reproduce on the board

Install g++ with C++17 support and the libbsnnrt and libbsrpc development files on the board. Start Bash at the repository root and select the target platform.

```bash
CHIP=c1200  # NX-5000-D016-M: c1200, NX-3000-D008-M: a1000
sh tools/bench/build.sh
sh tools/verify.sh --chip "$CHIP" reid-mobilenetv2
sh tools/benchmark.sh reid-mobilenetv2 --chip "$CHIP"
```

## Retrieval accuracy

This page reports on-board inference performance. To evaluate retrieval accuracy, calculate Rank-1 and mAP separately using the Market-1501 query and gallery sets.
