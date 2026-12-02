# J082 Joining Metal Chains

Source: HKOI judge, Local Competitions — HKOI Junior (judge.hkoi.org/task/J082). (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

N chains of given lengths (a single ring is a chain of length 1) must be joined into one long chain. Opening a ring at the end of a chain lets it link another chain; alternatively a chain can be taken apart and each of its rings used to join two other chains. Find the minimum number of open-and-close operations.

## Answer

Count components: dismantling d chains of total length A creates A loose rings and A − d extra components; each loose ring used as a joiner merges three components into one, a direct in-place join merges two, and surplus rings can be attached singly. Solving the accounting gives cost N − d − 1 when A ≤ N − d − 1 and cost A otherwise. Dismantling the d smallest chains minimises A, so with A_d the sum of the d smallest lengths the answer is min over d of (A_d ≤ N − d − 1 ? N − d − 1 : A_d); d = 0 is the naive N − 1.

Validation: both samples reproduce (3, and 2 for the four 2-chains of the statement's own example), and 60 random small instances agree with a Dijkstra search over the full state space of chain multisets and loose rings. Nothing was submitted to the judge; solutions are written and tested locally only.
