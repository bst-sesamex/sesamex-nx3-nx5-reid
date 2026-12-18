# Person Re-Identification (ReID) · `resnet50-bot-reid-c1200`

Person re-identification · NX-5 (C1200) · BSTNNX `8.3.1-de1720ad` · model `resnet50-bot-reid`

## Test environment

| Item | Value |
|---|---|
| Board | Aura · NX-5 (C1200) |
| System | BST OS `V2.1.1_20261210-224245_391612`, kernel `6.1.64-rt17` |
| Runtime | libbsnnrt `0.13.0`, bstnpu `0.2.3`, firmware `master-v8.0.0`, auto engine |
| Tool | `tools/bench/bsnn_bench` (native C++17 build) |
| Method | Random input, batch 1. One untimed warm-up. Each of three rounds averages N synchronous `bsnn_run` + `bsnn_wait` calls. Report the median of the round means. Exclude input copies, explicit memory synchronization, CPU preprocessing and postprocessing. |
| Round length | A separate probe selects 50, 20, 8 or 3 calls per round at thresholds of 15, 80 and 300 ms. |
| Stability | Separate back-to-back run for at least 5 seconds after timing. |
| Date | 2026-12-18 |

## Results

| Item | Value |
|---|---|
| Timing status | Completed |
| Latency (median) | **4.794 ms** (rounds: 4.799, 4.792, 4.794 ms, 50 inferences per round) |
| Equivalent rate | **208.59 FPS** |
| Probe latency | 4.800 ms |
| NPU memory | 44.4 MiB (weights 30.8 MiB, internal 13.4 MiB, I/O 0.1 MiB) |
| Stability | 1039 inferences in 5.00 s, 0 failures |
| Model UID | `0x68f049ad` |

Equivalent FPS uses the unrounded package latency. A split-model estimate sums the displayed per-package latencies once each, excluding inter-stage work and repeated calls. Stability counts use a separate wall-clock interval. This timing test does not validate output accuracy.

## Inputs and outputs

| Tensor | Shape | Type | Format | Layout |
|-|-|-|-|-|
| input `input` | 1x3x256x128 | INT8 | DEFAULT | WHD |
| outputs | 1 tensor | | | |

## Package

Directory `model/c1200/resnet50-bot-reid-c1200/`, compiled from [`conversion/configs/c1200/resnet50-bot-reid-c1200/reid.yaml`](../../../conversion/configs/c1200/resnet50-bot-reid-c1200/reid.yaml).

| File | Size (bytes) | SHA256 |
|-|-:|-|
| `resnet50-bot-reid.ModelGraph.bin` | 360 | `7a721d2ce44fd5cec59c271b210834b667238a750bb266d395589d836ac1a27c` |
| `resnet50-bot-reid.ModelGraph.bin.txt` | 6,173 | `cc80d11b2aa27dc3764244c15b26de986d5958aa2354aba7c9b53e285250dea0` |
| `resnet50-bot-reid.meta` | 1,573 | `b9d321a357585d015c496f58587acaf289f7f5be4050acdee7213fae389f6a84` |
| `resnet50-bot-reid.sdag.bin` | 33,024 | `3dd06a6c122387406328629e55603630f8a11535d014a1908b47f4a23ba1d318` |
| `weights.bin` | 32,317,696 | `04b7403b5403d3226ed34e813002ce0e5ec844658cb14b41b8beedda905c533d` |

## Reproduce

On the board, from the repository root:

```bash
sh tools/verify.sh --chip c1200 resnet50-bot-reid
sh tools/benchmark.sh resnet50-bot-reid --chip c1200
```
