# J054 Competition

Source: HKOI judge, Local Competitions — HKOI Junior (judge.hkoi.org/task/J054). (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

Our N students (scores A) are assigned one per round against the opposing school's fixed order (scores B, all scores distinct). A round is won when our student's score is higher. Maximise the number of rounds won.

## Answer

Classic greedy: process the opponents in increasing score and always spend the smallest of our remaining scores that still beats the current opponent (multiset with upper_bound). Any win achievable with a larger score stays achievable after swapping in the smallest sufficient one, so the greedy count is optimal.

Validation: the sample reproduces (2), and 50 random instances with N ≤ 8 agree with an exhaustive assignment DP over subsets. Nothing was submitted to the judge; solutions are written and tested locally only.
