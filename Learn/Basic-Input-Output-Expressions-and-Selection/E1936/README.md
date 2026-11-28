# E1936 — Two's Complement Representation

Source: https://judge.hkoi.org/task/E1936 · Output-only task (no input) unless stated otherwise

## Problem

Output-only task. Part 1: find the 8-bit two's complement of −37 — invert the bits of +37 (00100101₂) to get 11011010₂, then add 1, giving 11011011₂. Part 2: interpret 11100101₂ as an 8-bit signed integer — its unsigned value is 229, and since bit 7 is 1, the signed value is 229 − 256 = −27. Submit the two lines specified in the Output section.

## Output

Two lines: the 8-bit two's complement representation of −37, then the signed denary value of 11100101₂.
> **Note:** The supplied program as printed on the judge actually prints three lines (the bit string space-separated, then 229, then −27), which conflicts with the page's own Output section specifying two lines. output.txt follows the Output section.

## Answer

See [`output.txt`](./output.txt) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
