# M2102 Social Distancing and miamia

Source: [HKOI Online Judge — M2102](https://judge.hkoi.org/task/M2102) · Standard I/O · Time limit 2.000 s · Memory limit 256 MB · Mini Competition 0.

## Problem

Evaluate a music chart (line feeds ignored, total length ≤ 5×10⁶ chars): `&R` sets the base length; `(B)` / `{V}` set BPM / note value; every note is comma-terminated — `T,` single, `[…],` multiple, a lone `,` a rest — and lasts 240/(B·V) seconds with the values then in force. Output R plus all note durations, to 6 decimal places.

Samples: a chart of 16 half-second notes over base 1.2 → 9.200000; a chart with elements split across lines (including a note's terminating comma starting the next line) → 4.625000.

## Answer

[solution.cpp](solution.cpp). Single pass over the concatenated input: on a digit or `[` add one note duration and consume the terminating comma; a bare comma is a rest. The cross-line comma split in Sample 2 pins down the tokenisation. Verified against an independent tokeniser on random charts with random line splits.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
