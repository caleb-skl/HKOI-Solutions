# J221 Bus Route Category

Source: HKOI judge, Local Competitions — HKOI Junior (judge.hkoi.org/task/J221). (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

A bus route number consists of an optional uppercase letter prefix, a number between 1 and 999 with no leading zeros, and an optional uppercase letter suffix. Four tables map the prefix, the hundreds digit, the tens digit and the suffix to categories (e.g. prefix N → Overnight, hundreds digit 2 → Air-conditioned, tens digit 9 → East District, suffix X → Express; unlisted letters or digits are invalid). The pairs (Overnight, Peak Hour) and (Holiday, Peak Hour) are also invalid. Print the categories in the order C (tens), B (hundreds), D (suffix), A (prefix), skipping Normal entries — except that a single "Normal" is appended exactly when A, B and D are all Normal — or print "Invalid".

## Answer

Direct rule implementation: parse the three parts, look up each category, check validity (any invalid part or an incompatible pair), and format the output per the ordering and Normal rules.

Validation: all five samples reproduce exactly. Nothing was submitted to the judge; solutions are written and tested locally only.
