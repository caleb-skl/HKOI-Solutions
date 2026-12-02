# J012 Grey Code

Source: HKOI judge, Local Competitions — HKOI Junior (judge.hkoi.org/task/J012). (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

Construct a Gray code of length n (1 ≤ n ≤ 10): all 2ⁿ binary strings of length n in a sequence where consecutive strings — including last-to-first — differ in exactly one bit. The sequence must start with the given first element. (The statement allows any such sequence.)

## Answer

Take the standard reflected Gray code g(i) = i XOR (i >> 1), which is a cycle starting at 0…0, and XOR every codeword with the given start value. XOR with a constant preserves Hamming distances, so the result is still a cyclic Gray code, and it starts with the required element. (The resulting sequence generally differs from the sample's, which is one of many valid codes.)

Validation: a checker verified 30 random (n, start) pairs for completeness, distinctness, the start element, and the one-bit rule including wrap-around. Nothing was submitted to the judge; solutions are written and tested locally only.
