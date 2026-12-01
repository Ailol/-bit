# NITMAP · Semantik ≡

**m3d is fokus. n3k grazes lightly. nek attends to building the right thing.**

## The first register

The existing -bit vocabulary is the conceptual input, not a medical model or a validated theory of human cognition.

| Reference | Proposed computational responsibility |
|---|---|
| a'bit | Admitted input / expression |
| c=prepp | Explicit context and typing |
| d'term | Canonical term dictionary |
| e'tensor | Time and scope |
| l'bit | Linguistic particles, polarity and modality |
| s'bit | Semantic equivalence classes and residuals |
| k'bit | Boundary: stop or abstain when equivalence is not justified |

These are proposed implementation mappings, not replacements for the existing definitions.

## Compaction ≡ · Kompaktion = ≡ = · Kompakt =

For admitted content x, a caller supplies a reviewed typed meaning tuple M(x). Two known tuples are equivalent only if subject, predicate, object, context, time, unit, scope, polarity and modality all match. Unknown or ambiguous meaning gets class ID 0 and is never treated as equivalent to another unknown entry.

Register record: LE32(class ID) || LE32(source ID). Eight bytes. IDs are local to the register and not cryptographic identifiers.

The source ID preserves distinct original wording. Restore resolves it through the immutable source table after checking class consistency. This is a semantic index, not an eight-byte encoding of all source content. Dictionary, source bytes, metadata and index overhead must be counted before claiming compression.

## Implementation

[semantik.c](semantik.c) is a standalone C11 test fixture. Its 64-entry register borrows immutable caller-owned source buffers; callers must keep them alive. The class lookup is linear, not a production database. Typed IDs are supplied by the caller, not inferred from text. The fixtures deliberately vary supplied metadata independently of source bytes to test the register contract. No NLP, persistent storage, network access or medical decisions are implemented.

## Verification

Linux GCC 14.2.0, C11, O2, warnings as errors, UBSan with no recovery:

```sh
gcc -std=c11 -O2 -Wall -Wextra -Werror -fsanitize=undefined -fno-sanitize-recover=all semantik.c -o semantik
./semantik
```

PASS: semantic key, polarity/time/modality/unit separation, abstention, exact source, invalid IDs, capacity.

Next: a reviewed content-to-tuple adapter; then held-out paraphrase, negation, quantity/unit, ambiguity, context and scope cases; then persistent dictionary and exact source restoration. Report false merges separately from missed merges. m3d requires synthetic or authorized non-identifying data and qualified review; do not infer diagnoses or collect people's data.

**= ≡ =**
