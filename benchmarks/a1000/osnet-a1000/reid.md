# Person Re-Identification (ReID) · `osnet-a1000`

Person re-identification · NX-3 (A1000) · BSTNNX `8.3.1-de1720ad` · model `reid-osnet`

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
| Latency (median) | **3.997 ms** (rounds: 3.998, 3.997, 3.994 ms, 50 inferences per round) |
| Equivalent rate | **250.17 FPS** |
| Probe latency | 4.008 ms |
| NPU memory | 8.6 MiB (weights 3.0 MiB, internal 5.5 MiB, I/O 0.1 MiB) |
| Stability | 1242 inferences in 5.00 s, 0 failures |
| Model UID | `0x4b107929` |

Equivalent FPS uses the unrounded package latency. A split-model estimate sums the displayed per-package latencies once each, excluding inter-stage work and repeated calls. Stability counts use a separate wall-clock interval. This timing test does not validate output accuracy.

## Inputs and outputs

| Tensor | Shape | Type | Format | Layout |
|-|-|-|-|-|
| input `images` | 1x3x256x128 | UINT8 | RGB888P | WHD |
| outputs | 1 tensor | | | |

## Package

Directory `model/a1000/osnet-a1000/`, compiled from [`conversion/configs/a1000/osnet-a1000/reid.yaml`](../../../conversion/configs/a1000/osnet-a1000/reid.yaml).

| File | Size (bytes) | SHA256 |
|-|-:|-|
| `reid.ModelGraph.bin` | 820 | `93f4d3178647ae1b3199da5204dd646aeb340c60f20ea2e9710f70ea30f675e3` |
| `reid.ModelGraph.bin.txt` | 13,865 | `0878b83a303ac8cf3da066688206cf681521275f7cbdf2556e86c27a457fc3c4` |
| `reid.meta` | 1,544 | `3f03d947466131f5f01b5fe6339ab3b6962fbf791fd2aa60ea52582b6dfeea70` |
| `reid.sdag.bin` | 73,216 | `9be2745ae8aaaba98f4345ae77267f2cb9514fa0119576367c163e50786ebfea` |
| `weights.bin` | 3,161,152 | `31736b354bbd83d6860d0e0d6fd99a21b32f6d84b1e12d674bd4077213222019` |

## Reproduce

On the board, from the repository root:

```bash
sh tools/verify.sh --chip a1000 reid-osnet
sh tools/benchmark.sh reid-osnet --chip a1000
```
