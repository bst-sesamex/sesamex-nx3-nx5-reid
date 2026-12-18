# Person Re-Identification (ReID) · `osnet-c1200`

Person re-identification · NX-5 (C1200) · BSTNNX `8.3.1-de1720ad` · model `reid-osnet`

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
| Latency (median) | **2.656 ms** (rounds: 2.659, 2.649, 2.656 ms, 50 inferences per round) |
| Equivalent rate | **376.53 FPS** |
| Probe latency | 2.688 ms |
| NPU memory | 8.9 MiB (weights 3.0 MiB, internal 5.8 MiB, I/O 0.1 MiB) |
| Stability | 1876 inferences in 5.00 s, 0 failures |
| Model UID | `0x6ebc882f` |

Equivalent FPS uses the unrounded package latency. A split-model estimate sums the displayed per-package latencies once each, excluding inter-stage work and repeated calls. Stability counts use a separate wall-clock interval. This timing test does not validate output accuracy.

## Inputs and outputs

| Tensor | Shape | Type | Format | Layout |
|-|-|-|-|-|
| input `images` | 1x3x256x128 | UINT8 | RGB888P | WHD |
| outputs | 1 tensor | | | |

## Package

Directory `model/c1200/osnet-c1200/`, compiled from [`conversion/configs/c1200/osnet-c1200/reid.yaml`](../../../conversion/configs/c1200/osnet-c1200/reid.yaml).

| File | Size (bytes) | SHA256 |
|-|-:|-|
| `reid.ModelGraph.bin` | 820 | `93f4d3178647ae1b3199da5204dd646aeb340c60f20ea2e9710f70ea30f675e3` |
| `reid.ModelGraph.bin.txt` | 13,865 | `0878b83a303ac8cf3da066688206cf681521275f7cbdf2556e86c27a457fc3c4` |
| `reid.meta` | 1,542 | `382f07676e0b602dcfdfd6318063f5289516bd5d71772a33af90de3785495112` |
| `reid.sdag.bin` | 73,472 | `bd4a1688825dd8ade3832cf827dca1ca63080d45b99fd8fad4306a3c1d58fb16` |
| `weights.bin` | 3,165,952 | `719b09800b18771835ad3280feaaee6fc5959d825b1849ac06a2c345d6d64ea5` |

## Reproduce

On the board, from the repository root:

```bash
sh tools/verify.sh --chip c1200 reid-osnet
sh tools/benchmark.sh reid-osnet --chip c1200
```
