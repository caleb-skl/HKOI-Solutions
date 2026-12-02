# J062 Bit Split

Source: HKOI judge, Local Competitions — HKOI Junior (judge.hkoi.org/task/J062). (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

A file is split into N pieces shared between M computers; computer 1 starts with all pieces valid. BitS sometimes tries to upload pieces it does not really have — those "fake" pieces carry invalid data and are rejected by the receiver, while pieces the source genuinely holds are accepted as valid. Given K transfers in chronological order, find every computer that ends up holding all N valid pieces.

## Answer

Direct simulation: keep each computer's set of valid pieces; a transfer adds piece a to the destination exactly when the source holds a validly at that moment. Report the computers whose set reaches size N, in ascending order.

Validation: the sample reproduces (computers 1 and 2), and 60 random transfer logs agree with an independent simulation. Nothing was submitted to the judge; solutions are written and tested locally only.
