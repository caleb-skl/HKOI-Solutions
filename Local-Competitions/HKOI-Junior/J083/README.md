# J083 Count 1s

Source: HKOI judge, Local Competitions — HKOI Junior (judge.hkoi.org/task/J083). (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

Find the total number of 1s in the binary representations of all integers from 1 to N, where N can be as large as 2^58.

## Answer

Count bit by bit: for bit b, the pattern of that bit over consecutive integers has period 2^(b+1) with 2^b ones per period; add the full periods plus the partial remainder. The maximum total (about 58·2^57) still fits in a signed 64-bit integer; intermediate products use __int128.

Validation: the sample reproduces (7 for N = 5), and random values — including 2^k − 1 and 2^k + r forms up to 2^58 — agree with direct popcount summation and an independent per-bit computation. Nothing was submitted to the judge; solutions are written and tested locally only.
