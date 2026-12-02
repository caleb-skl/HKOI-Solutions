# J242 Digit Cipher

Source: HKOI judge, Local Competitions — HKOI Junior (judge.hkoi.org/task/J242). (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

Digits 0–9 are encoded by a fixed permutation of the letters A–J. Given a permutation M in the input and N encoded strings that are known to be consecutive integers in order, determine the mapping (output the digit→letter string), or output −1 if none exists.

## Answer

The permutation M given in the input is checked first — decode every string under M (values fit in __int128) and test consecutiveness and the no-leading-zero rule; in all samples M is exactly the answer. If M fails, constraints are derived from each adjacent pair of strings: their longest common prefix ends exactly at the incremented digit; the suffix after it in the first string must be one repeated letter (digit 9), in the second one repeated letter (digit 0), and the two letters at the increment position satisfy digit(next) = digit(prev) + 1. A length increase by one forces the all-9s → 100…0 pattern, fixing digits 9, 1 and 0. The successor relations form chains of letters that must occupy consecutive digits; forced digits anchor some chains, the rest are placed by backtracking on the digit line 0–9 with leading letters barred from digit 0, and any complete placement is verified by decoding all strings before it is output.

Validation: all three samples reproduce; 120 generated instances (random mappings and consecutive runs, including rollovers at 1000 and 100000, with the true M or a random M supplied) all yield a valid mapping, and 150 random garbage instances agree with a brute-force search over letter assignments. Nothing was submitted to the judge; solutions are written and tested locally only.
