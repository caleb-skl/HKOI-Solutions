# S231 — Ambiguous Undecimal System

Source: HKOI (Senior), Local Competitions — https://judge.hkoi.org/task/S231 (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

In Alice's undecimal system, numbers are written in base 11 with digits 0–10, and the digit 10 is written as the two characters "10". A string is therefore ambiguous: each occurrence of "10" may be read as the single digit 10 or as the digits 1, 0. Given two different strings X and Y (no leading zeros, length up to 10^6), decide whether X > Y for every pair of readings (output ">"), X < Y for every pair (output "<"), or neither can be inferred (output "?").

## Answer

For a fixed string, its largest reading is the one with no merges at all — every character a separate digit. Its smallest reading merges every "10" into the digit 10: occurrences of "10" can never overlap (the pattern has no self-overlap), so all of them can be merged simultaneously, and fewer digits always means a smaller value because every digit is < 11 and the leading digit is at least 1, so a d-digit value is less than any (d+1)-digit value. Both extreme readings are therefore unique and computable in one scan.

X is greater than Y under all readings iff min(X) > max(Y), and smaller under all readings iff max(X) < min(Y); otherwise the answer is "?". Readings are compared as base-11 digit sequences — first by length, then lexicographically — so no big integers are ever materialised and the whole algorithm is linear.

Verified on all four samples and against exhaustive enumeration of all readings for 300 random pairs of short strings.
