# J022 Lovely String

Source: HKOI judge, Local Competitions — HKOI Junior (judge.hkoi.org/task/J022). (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

Letters have values A = 1, …, Z = 26. A lovely string has at least two characters and every adjacent pair (v₁, v₂) satisfies 5·v₁ ≤ 4·v₂ (e.g. DE is lovely, EF is not). Given a character, output all lovely strings ending with that character, in alphabetical order.

## Answer

The condition forces v₂ > v₁, so lovely strings are strictly increasing letter sequences. A depth-first search that always tries the smallest admissible next letter first enumerates exactly the lovely strings ending at the target, in lexicographic order (letters that can never reach the target, such as F before G, are excluded automatically because their successors would overshoot it).

Validation: the sample reproduces (the 31 strings ending in G), and an exhaustive subset-enumeration check agrees for every target letter A–Z. Nothing was submitted to the judge; solutions are written and tested locally only.
