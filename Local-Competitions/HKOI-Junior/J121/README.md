# J121 Outstanding Integer

Source: HKOI judge, Local Competitions — HKOI Junior (judge.hkoi.org/task/J121). (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

An integer is outstanding if every digit after the first two equals the unit digit of the product of the two preceding digits (integers with fewer than 3 digits always qualify). Count the outstanding integers in [a, b], where a and b can be as large as 10^100.

## Answer

An outstanding integer is completely determined by its first two digits, so there are exactly 9 of length 1 and 90 of each greater length. Count(x) sums the whole lengths below |x| and, at length |x|, generates all 90 digit sequences and counts those not exceeding x by string comparison; the answer is Count(b) − Count(a − 1) with a − 1 computed by string decrement. The count itself fits in 64 bits (at most about 9,000).

Validation: both samples reproduce, 60 random ranges up to 20,000 match a per-number brute force, and 30 random bounds of 20–100 digits match an independent implementation. Nothing was submitted to the judge; solutions are written and tested locally only.
