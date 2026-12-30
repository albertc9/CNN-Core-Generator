# CNN-Core-Generator

This codebase contains a CNN generator for high-energy neutrino detection. With
the introduction of [RAVEL (Rate-Aware Vectorized Engine for
Low-latency)](https://github.com/albertc9/RAVEL), an independently developed
library for CNN conversion and throughput-oriented optimization, the complete
generation flow now lives in the fewer-than-100-line [`generator.py`](generator.py).

The checked-in reference targets `xcku5p-ffvb676-2-e` at 5 ns. On Linux with
Python 3.11, install RAVEL (recommend a venv) and run:

```bash
python -m pip install ravel-hls==1.9.0
python generator.py
```

Vitis HLS is required only for vendor synthesis and RTL co-simulation.
After loading its environment, run:

```bash
cd cnn_core
vitis_hls -f build_prj.tcl
```

## Repository layout

```text
generator.py   The Python script
models/        Keras models, with the verification data of the newer ones
data/          Test inputs and labels
cnn_core/      Generated project
```

The generated firmware is under `cnn_core/firmware/`. RAVEL records the model,
configuration, interface, and source-verification facts in
`cnn_core/ravel_manifest.json`.

The RTL is generated under `cnn_core/cnn_core_prj/solution1/impl`.

## Reports and logs

- HLS synthesis: `cnn_core/cnn_core_prj/solution1/syn/report/cnn_core_csynth.rpt`
- RTL co-simulation: `cnn_core/cnn_core_prj/solution1/sim/report/cnn_core_cosim.rpt`
- C/RTL outputs: `cnn_core/tb_data/csim_results.log` and
  `cnn_core/tb_data/rtl_cosim_results.log`
- Vitis HLS log: `cnn_core/vitis_hls.log`
- Vivado OOC synthesis utilization: `cnn_core/vivado_synth.rpt`
- Vivado OOC place and route: `cnn_core/cnn_core_prj/solution1/routed_ooc/`
- Vivado log: `cnn_core/vivado.log`

Large reproducible HLS/Vivado databases are ignored.

## Interface

The core reads 32 words of 512 bits per 256 x 4 window and returns one score.

| Stream | Type | Bits |
| --- | --- | --- |
| `waveform` | `ap_fixed<10,5>`, step 1/32 | low 10 bits of each 16-bit slot |
| `layer17_out` | `ap_fixed<12,8>`, step 1/16, saturating | low 12 bits of 16, upper bits zero |

The input type is fixed with `HLS.InputPrecision`; it truncates and wraps, so the
source must round and saturate its samples. The model's own input type,
`ap_fixed<10,4>`, is applied inside the core. The output port name and the score
type follow the model and can change with the next one.

## Performance

The figures below are for the depthwise model with a hidden Dense layer of 32
(`k7s2_depthwise_dense32_narrow`, 29,137 parameters), generated with RAVEL 1.9.0
using P8/D4 and `Optimization.TargetII: 90`. C simulation and RTL co-simulation
give identical results for the 96 built-in windows. The committed
[HLS report](cnn_core/cnn_core_prj/solution1/syn/report/cnn_core_csynth.rpt) and
[routed reports](cnn_core/cnn_core_prj/solution1/routed_ooc) are authoritative.

| Performance            |                   Result |
| ---------------------- | -----------------------: |
| Target clock           |           200 MHz (5 ns) |
| Latency                |     79 cycles (0.395 us) |
| Initiation interval    |                69 cycles |
| Theoretical throughput | 2.90 million inferences/s |

Latency in microseconds and theoretical throughput are calculated from the HLS
cycle counts at the target clock frequency.

| Resource   |   Used | Available | Utilization (KU5P) |
| ---------- | -----: | --------: | -----------------: |
| CLB LUTs   | 28,426 |   216,960 |             13.10% |
| Flip-flops | 25,367 |   433,920 |              5.85% |
| DSP48E2    |    148 |     1,824 |              8.11% |
| BRAM tiles |     22 |       480 |              4.58% |
| URAM       |      0 |        64 |              0.00% |

The resource figures are from an out-of-context place and route of one core with
Vivado 2023.2. Timing is met at 5 ns with a setup slack of +0.397 ns and a hold
slack of +0.023 ns.

## License

This project is licensed under the Apache License 2.0. See [LICENSE](LICENSE).
