# h'bit · happy bits 💛 <folding moment>


![Precompacted throughput: 11.37B modeled TLC cells/s; speedup: 62.81× against scalar baseline.](happy-bits.svg)
A colouring style for presenting a verified benchmark: a short label, a large result, and its unit or baseline. Keep the meaning readable without colour.

| Colour | Token | Use |
| --- | --- | --- |
| Spectral | `#83B9CD` | Throughput |
| Lumre | `#DFBD78` | Relative speedup |
| Graphite | `#A7A5BF` | Labels and context |
| Ivory | `#F5F2EB` | Verification |
| Pitch | `#080809` | Background |

## First bit · Elektrikal [=]

[Original benchmark log](https://github.com/Ailol/TheFoundry/blob/a98874f994dcdea3d006486d289a3b6fd1b02cec/The%20sentry/compaction/elektrikal_bench_results.txt) · [C99 harness](https://github.com/Ailol/TheFoundry/blob/a98874f994dcdea3d006486d289a3b6fd1b02cec/The%20sentry/compaction/elektrikal_bench.c)

11.366613 billion modeled cells/s; 62.81× scalar-relative speedup. AMD EPYC 9V74, GCC 14.2.0, auto-vectorization disabled, best of three runs. 1,835,136 threshold/thermometer checks passed. CPU-resident prepacked logical states, not physical NAND throughput. Packing cost excluded from this result.

The broader definition of h'bit is left open for its author.
