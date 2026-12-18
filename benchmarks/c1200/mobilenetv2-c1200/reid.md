# Person Re-Identification (ReID) · `mobilenetv2-c1200`

Person re-identification · NX-5 (C1200) · BSTNNX `8.3.1-de1720ad` · model `reid-mobilenetv2`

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
| Latency (median) | **0.461 ms** (rounds: 0.461, 0.468, 0.457 ms, 50 inferences per round) |
| Equivalent rate | **2169.86 FPS** |
| Probe latency | 0.475 ms |
| NPU memory | 3.3 MiB (weights 3.1 MiB, internal 0.1 MiB, I/O 0.1 MiB) |
| Stability | 10598 inferences in 5.00 s, 0 failures |
| Model UID | `0xe8893dbd` |

Equivalent FPS uses the unrounded package latency. A split-model estimate sums the displayed per-package latencies once each, excluding inter-stage work and repeated calls. Stability counts use a separate wall-clock interval. This timing test does not validate output accuracy.

## Inputs and outputs

| Tensor | Shape | Type | Format | Layout |
|-|-|-|-|-|
| input `images` | 1x3x256x128 | UINT8 | RGB888P | WHD |
| outputs | 1 tensor | | | |

## Package

Directory `model/c1200/mobilenetv2-c1200/`, compiled from [`conversion/configs/c1200/mobilenetv2-c1200/reid.yaml`](../../../conversion/configs/c1200/mobilenetv2-c1200/reid.yaml).

| File | Size (bytes) | SHA256 |
|-|-:|-|
| `reid.ModelGraph.bin` | 48 | `261f108643d8fbdc3e258e411e18231b72ba9f52b1caa26b52abc168631bbed5` |
| `reid.ModelGraph.bin.txt` | 631 | `107b786b468828a4552cd86797f056edb5b7c918860fe90e35f1b913ae4bee1e` |
| `reid.meta` | 1,549 | `788eb7f0c10dd9490a89cdb3f38584d80d4c854a39b3a5de05a5725685fc7d23` |
| `reid.sdag.bin` | 5,888 | `0bc89f370100b2a3dc60a9195471f127a819d45287d0c22f32c81e57278c5382` |
| `weights.bin` | 3,294,464 | `6874a0a87bfad334d2f51d2ec459cd3f6486d18d9e12a62e89287f825495f0a2` |

## Reproduce

On the board, from the repository root:

```bash
sh tools/verify.sh --chip c1200 reid-mobilenetv2
sh tools/benchmark.sh reid-mobilenetv2 --chip c1200
```
