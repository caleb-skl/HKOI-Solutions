# J251 Spelling Bee

Source: HKOI judge, Local Competitions — HKOI Junior (judge.hkoi.org/task/J251). (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

Given the centre letter C, the six surrounding letters H and a word W: if W has fewer than 4 letters output TOO SHORT; else if W does not contain C output NO CENTER LETTER; otherwise output the score — 1 point for a 4-letter word, n points for a word of n ≥ 5 letters, plus 7 bonus points if the word is a pangram (uses all 7 letters).

## Answer

Direct implementation of the rules; TOO SHORT is checked before NO CENTER LETTER (sample 6 is both too short and missing the centre, and expects TOO SHORT).

Validation: all seven samples reproduce exactly. Nothing was submitted to the judge; solutions are written and tested locally only.
