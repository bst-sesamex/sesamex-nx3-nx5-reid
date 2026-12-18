# Person Re-Identification (ReID) · `resnet50-bot-reid-a1000`

Person re-identification · NX-3 (A1000) · BSTNNX `8.3.1-de1720ad` · model `resnet50-bot-reid`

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
| Latency (median) | **6.970 ms** (rounds: 6.971, 6.969, 6.970 ms, 50 inferences per round) |
| Equivalent rate | **143.48 FPS** |
| Probe latency | 6.981 ms |
| NPU memory | 44.4 MiB (weights 30.8 MiB, internal 13.4 MiB, I/O 0.1 MiB) |
| Stability | 715 inferences in 5.00 s, 0 failures |
| Model UID | `0xdf2534f1` |

Equivalent FPS uses the unrounded package latency. A split-model estimate sums the displayed per-package latencies once each, excluding inter-stage work and repeated calls. Stability counts use a separate wall-clock interval. This timing test does not validate output accuracy.

## Inputs and outputs

| Tensor | Shape | Type | Format | Layout |
|-|-|-|-|-|
| input `input` | 1x3x256x128 | INT8 | DEFAULT | WHD |
| outputs | 1 tensor | | | |

## Package

Directory `model/a1000/resnet50-bot-reid-a1000/`, compiled from [`conversion/configs/a1000/resnet50-bot-reid-a1000/reid.yaml`](../../../conversion/configs/a1000/resnet50-bot-reid-a1000/reid.yaml).

| File | Size (bytes) | SHA256 |
|-|-:|-|
| `resnet50-bot-reid.ModelGraph.bin` | 360 | `7a721d2ce44fd5cec59c271b210834b667238a750bb266d395589d836ac1a27c` |
| `resnet50-bot-reid.ModelGraph.bin.txt` | 6,173 | `cc80d11b2aa27dc3764244c15b26de986d5958aa2354aba7c9b53e285250dea0` |
| `resnet50-bot-reid.meta` | 1,575 | `96eafa614edcb653d459df20ab48b18a12c13adebee18a27030a4263d42fde65` |
| `resnet50-bot-reid.sdag.bin` | 33,280 | `1f2ff6ade7e4a9c1092a0d534da0f0f48cca8bda4f1ae9398648d53123a18b8f` |
| `weights.bin` | 32,317,504 | `12530164393b45fe807666f8a87ecb0474a569c648659bfbae623afcfc9d5d62` |

## Reproduce

On the board, from the repository root:

```bash
sh tools/verify.sh --chip a1000 resnet50-bot-reid
sh tools/benchmark.sh resnet50-bot-reid --chip a1000
```
