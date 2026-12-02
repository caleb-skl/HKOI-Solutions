# G252 — Maths or Music?

Source: HKGOI, Local Competitions (https://judge.hkoi.org/task/G252). Time limit 1.000 s, memory 256 MB. (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

The secret word W is either MATHS or MUSIC. Given a guess S (five distinct uppercase letters) and its feedback T (five characters over {G, Y, B} — G: correct letter in the correct spot; Y: the letter occurs in W at a different spot; B: the letter does not occur in W), decide which word is consistent with the feedback, or output UNSURE if both are. At least one candidate is guaranteed consistent.

## Answer

`solution.cpp` (C++20): compute the feedback of S against each candidate and compare with T. No duplicate-count rule is needed, because the letters of S and of both candidates are all distinct, so plain per-position presence checks give the exact feedback.

## Verification

All six samples reproduced (MUSIC, MUSIC, MATHS, MUSIC, MATHS, UNSURE); each was also recomputed by hand from the rules during research.
