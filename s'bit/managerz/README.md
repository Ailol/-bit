# managerz bit

Mapping only. No license designation or semantic assignments.

```text
10.10 : 10.10
C01   : C02
A B   : OP MGR
```

Proposed 20-bit packing, low bit first: A [0..4], B [5..9], OP [10..14], MGR [15..19]. Letter IDs a..z are ordinals 0..25, not meanings. IDs 26..31 reserved. OP 1 is XOR; remaining codes unassigned. MGR 0 is the only admitted value in this prototype; all others reserved. XOR of operand IDs returns a raw five-bit result, not necessarily a letter. XOR on the operator field toggles code bit 0, leaves operands and managerz intact, and is reversible. It does not authorize execution. The givenz notation is retained as written; the binary mapping is provisional. The byte prefix is metadata, not executed.

Local Clang C11, O2, ASan + UBSan: 7,340,360 assertions passed over all 1,048,576 states, 676 admitted XOR frames. No new compiler, network transport, or licensing mechanism. The C storage type is an implementation choice, not part of the AI-facing contract.
