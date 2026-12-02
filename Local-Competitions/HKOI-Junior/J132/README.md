# J132 Queueing

Source: HKOI judge, Local Competitions — HKOI Junior (judge.hkoi.org/task/J132). (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

People queue with ID numbers: 8 digits starting with 1 (gold member), 8 digits starting with 0 (ordinary member), or 12 digits (non-member). Service is first-come-first-served with two exceptions: a non-member at the front who has been stalled fewer than two times is stalled when the second person is a member, and an ordinary member at the front who has never been stalled is stalled when the second person is a gold member. Given the queue and queries A_i, output the A_i-th person served for each query. N ≤ 50000.

## Answer

The statement does not say where a stalled person goes; the samples are consistent only with the stalled person being overtaken by exactly one place — the second person is served, and the stalled person stays at the front with their stall count increased (sending them to the back contradicts sample 1). Simulate with a deque under that reading: at each step, check the front two people against the two stall rules, otherwise serve the front.

Validation: both samples reproduce, including the sample-2 chain where one non-member is stalled twice by two different members before being served. Nothing was submitted to the judge; solutions are written and tested locally only.
