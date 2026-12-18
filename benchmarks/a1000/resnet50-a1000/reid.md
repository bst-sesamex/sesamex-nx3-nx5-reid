# Person Re-Identification (ReID) · `resnet50-a1000`

Person re-identification · NX-3 (A1000) · BSTNNX `8.3.1-de1720ad` · model `reid-resnet50`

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
| Latency (median) | **3.325 ms** (rounds: 3.325, 3.323, 3.325 ms, 50 inferences per round) |
| Equivalent rate | **300.78 FPS** |
| Probe latency | 3.327 ms |
| NPU memory | 25.0 MiB (weights 22.6 MiB, internal 2.3 MiB, I/O 0.1 MiB) |
| Stability | 1492 inferences in 5.00 s, 0 failures |
| Model UID | `0x542af0a8` |

Equivalent FPS uses the unrounded package latency. A split-model estimate sums the displayed per-package latencies once each, excluding inter-stage work and repeated calls. Stability counts use a separate wall-clock interval. This timing test does not validate output accuracy.

## Inputs and outputs

| Tensor | Shape | Type | Format | Layout |
|-|-|-|-|-|
| input `images` | 1x3x256x128 | UINT8 | RGB888P | WHD |
| outputs | 1 tensor | | | |

## Package

Directory `model/a1000/resnet50-a1000/`, compiled from [`conversion/configs/a1000/resnet50-a1000/reid.yaml`](../../../conversion/configs/a1000/resnet50-a1000/reid.yaml).

| File | Size (bytes) | SHA256 |
|-|-:|-|
| `reid.ModelGraph.bin` | 48 | `261f108643d8fbdc3e258e411e18231b72ba9f52b1caa26b52abc168631bbed5` |
| `reid.ModelGraph.bin.txt` | 631 | `107b786b468828a4552cd86797f056edb5b7c918860fe90e35f1b913ae4bee1e` |
| `reid.meta` | 1,554 | `c86056c0f1e0cbd96e0fde8b1e7df76b4c5cbe0241c91e8a75b719e014fdbeeb` |
| `reid.sdag.bin` | 10,496 | `59c6df6f954144018d7884d5e19cef46b2dd75b73c0387473df2b709392f3e78` |
| `weights.bin` | 23,683,136 | `5f939f571033f01bf87f3627da5fc475277271986a5498577dcf45729afa22e6` |

## Reproduce

On the board, from the repository root:

```bash
sh tools/verify.sh --chip a1000 reid-resnet50
sh tools/benchmark.sh reid-resnet50 --chip a1000
```
