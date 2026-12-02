# J111 WippiLeaks

Source: HKOI judge, Local Competitions — HKOI Junior (judge.hkoi.org/task/J111). (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

A message was encrypted with a Caesar shift D (per-case, non-letters unchanged). You are given k and X, the kth most frequent letter (counted case-insensitively) of the original message, plus the encrypted message. Decrypt it.

## Answer

Let Y be the kth most frequent letter of the encrypted message; then D = (Y − X) mod 26, and shifting every letter back by D (preserving case) recovers the message. Two statement quirks are worth recording: the printed sentence defining Y says "in the original message", but the page's own worked example and the sample both only work with Y taken from the encrypted message, which is the reading implemented here; and the page never defines tie-breaking for the frequency ranking — this solution ranks by count descending, then first occurrence, and the statement guarantees the solution is unique.

Validation: the sample reproduces exactly ("Gift presented by IsolatE."), and 150 random encrypt/decrypt round trips with known shifts are consistent. Nothing was submitted to the judge; solutions are written and tested locally only.
