# Person Re-Identification (ReID) · `resnet50-c1200`

Person re-identification · NX-5 (C1200) · BSTNNX `8.3.1-de1720ad` · model `reid-resnet50`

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
| Latency (median) | **1.944 ms** (rounds: 1.944, 1.941, 1.949 ms, 50 inferences per round) |
| Equivalent rate | **514.28 FPS** |
| Probe latency | 1.970 ms |
| NPU memory | 25.0 MiB (weights 22.6 MiB, internal 2.3 MiB, I/O 0.1 MiB) |
| Stability | 2563 inferences in 5.00 s, 0 failures |
| Model UID | `0x1d281a3c` |

Equivalent FPS uses the unrounded package latency. A split-model estimate sums the displayed per-package latencies once each, excluding inter-stage work and repeated calls. Stability counts use a separate wall-clock interval. This timing test does not validate output accuracy.

## Inputs and outputs

| Tensor | Shape | Type | Format | Layout |
|-|-|-|-|-|
| input `images` | 1x3x256x128 | UINT8 | RGB888P | WHD |
| outputs | 1 tensor | | | |

## Package

Directory `model/c1200/resnet50-c1200/`, compiled from [`conversion/configs/c1200/resnet50-c1200/reid.yaml`](../../../conversion/configs/c1200/resnet50-c1200/reid.yaml).

| File | Size (bytes) | SHA256 |
|-|-:|-|
| `reid.ModelGraph.bin` | 48 | `261f108643d8fbdc3e258e411e18231b72ba9f52b1caa26b52abc168631bbed5` |
| `reid.ModelGraph.bin.txt` | 631 | `107b786b468828a4552cd86797f056edb5b7c918860fe90e35f1b913ae4bee1e` |
| `reid.meta` | 1,551 | `fdac846dc466524816f52a73f7e1eb78d2d5ccb77904340c4c14c33e30e86b88` |
| `reid.sdag.bin` | 10,496 | `8254491cb0e3cacd190c45e24bfc9feb1efb33102edd1db7d6f9f0abe8f5e85a` |
| `weights.bin` | 23,683,328 | `bd81f013954515a26a941be4f50bd5b7d4ac0fb9aec876c6c6cf5cb1fda67647` |

## Reproduce

On the board, from the repository root:

```bash
sh tools/verify.sh --chip c1200 reid-resnet50
sh tools/benchmark.sh reid-resnet50 --chip c1200
```
