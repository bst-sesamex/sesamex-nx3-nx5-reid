# Person Re-Identification (ReID) · `mobilenetv2-a1000`

Person re-identification · NX-3 (A1000) · BSTNNX `8.3.1-de1720ad` · model `reid-mobilenetv2`

## Test environment

| Item | Value |
|---|---|
| Board | Kalos · NX-3 (A1000) |
| System | BST OS `2.1.0_20261117-001338_371859`, kernel `5.10.59+2.0.0-rt52` |
| Runtime | libbsnnrt `0.13.0`, bstnpu `0.1.5`, firmware `master-v8.0.0`, auto engine |
| Tool | `tools/bench/bsnn_bench` (native C++17 build) |
| Method | Random input, batch 1. One untimed warm-up. Each of three rounds averages N synchronous `bsnn_run` + `bsnn_wait` calls. Report the median of the round means. Exclude input copies, explicit memory synchronization, CPU preprocessing and postprocessing. |
| Round length | A separate probe selects 50, 20, 8 or 3 calls per round at thresholds of 15, 80 and 300 ms. |
| Stability | Separate back-to-back run for at least 5 seconds after timing. |
| Date | 2026-12-18 |

## Results

| Item | Value |
|---|---|
| Timing status | Completed |
| Latency (median) | **0.678 ms** (rounds: 0.680, 0.678, 0.676 ms, 50 inferences per round) |
| Equivalent rate | **1474.80 FPS** |
| Probe latency | 0.708 ms |
| NPU memory | 3.3 MiB (weights 3.1 MiB, internal 0.1 MiB, I/O 0.1 MiB) |
| Stability | 7081 inferences in 5.00 s, 0 failures |
| Model UID | `0xf238f90b` |

Equivalent FPS uses the unrounded package latency. A split-model estimate sums the displayed per-package latencies once each, excluding inter-stage work and repeated calls. Stability counts use a separate wall-clock interval. This timing test does not validate output accuracy.

## Inputs and outputs

| Tensor | Shape | Type | Format | Layout |
|-|-|-|-|-|
| input `images` | 1x3x256x128 | UINT8 | RGB888P | WHD |
| outputs | 1 tensor | | | |

## Package

Directory `model/a1000/mobilenetv2-a1000/`, compiled from [`conversion/configs/a1000/mobilenetv2-a1000/reid.yaml`](../../../conversion/configs/a1000/mobilenetv2-a1000/reid.yaml).

| File | Size (bytes) | SHA256 |
|-|-:|-|
| `reid.ModelGraph.bin` | 48 | `261f108643d8fbdc3e258e411e18231b72ba9f52b1caa26b52abc168631bbed5` |
| `reid.ModelGraph.bin.txt` | 631 | `107b786b468828a4552cd86797f056edb5b7c918860fe90e35f1b913ae4bee1e` |
| `reid.meta` | 1,551 | `4efa6cd7945d6abe984542efb2a8806f57bef3fc81d4b851363d330872ffb5b6` |
| `reid.sdag.bin` | 5,888 | `f1af7a2488e42cf46a11fa4f37d97bf9cbbdd1e179a87cb9b7acd5244eb5bd61` |
| `weights.bin` | 3,294,272 | `4d9ef886b4c20a7793298d04f8374a5a3659ce628ab3efaa442ad9cfb88c700d` |

## Reproduce

On the board, from the repository root:

```bash
sh tools/verify.sh --chip a1000 reid-mobilenetv2
sh tools/benchmark.sh reid-mobilenetv2 --chip a1000
```
