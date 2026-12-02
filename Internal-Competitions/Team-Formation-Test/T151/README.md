# T151 Conveyor Belt Sushi

Source: HKOI judge, Team Formation Test (judge.hkoi.org/task/T151). (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

A circular belt has N slots, initially full: slot i holds the sushi labelled i. Alice sits at a fixed slot K. For Q seconds she performs one action per second — TAKE (take the sushi currently at slot K, recording its label, or record −1 if the slot is empty), BLOCK (mark the sushi at slot K, and every unblocked sushi immediately to the right of a marked one is marked too — a chain to the right that stops at the first empty slot), or NOTHING. After the action, every unmarked sushi moves one slot to the left (slot 1 wraps to slot N), and the marks clear. Output the recorded label for each TAKE. N, Q ≤ 10^5.

Note on sources: the first research pass for this task transcribed an input format with an "M" and a line of sushi numbers that does not exist on the page (it also made both samples unsolvable). A screenshot-verified re-read established the format above; both samples then simulate exactly. The statement does not explicitly say whether the BLOCK chain wraps from slot N to slot 1; the filed solution treats the belt as fully circular (the chain wraps, and a chain covering the whole belt blocks everything), consistent with the circular movement rule.

## Answer

Track each sushi by a phase w = (label − 1 + delays) mod N, where delays counts how many times it has been blocked. After t seconds, sushi x sits at slot ((w_x − t) mod N) + 1. So the sushi at slot K is the one with w = (K − 1 + t) mod N, and the occupied run starting at slot K is a run of consecutive w values. BLOCK therefore increments the w of every sushi in that run by one — a rotation of the run together with the empty cell after it; TAKE is a point lookup and deletion at w = (K − 1 + t) mod N. A sqrt decomposition over the w-circle (blocks with lazy rotation offsets and occupied counts) gives point operations in O(1) and next-empty search plus range rotation in O(√N); a completely full belt is handled by a global offset increment. Total O((N + Q)√N) worst case, well within limits.

Validation: both samples reproduce exactly (1, 2 and 6, 7, 2, 3, 4, 5, −1, 8, 1), and the implementation matches a naive slot-by-slot simulation on 800 randomised small cases (including full belts, wrapping chains and empty-slot blocks). Nothing was submitted to the judge; solutions are written and tested locally only.
