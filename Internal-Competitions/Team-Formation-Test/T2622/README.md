# T2622 Chess Tournament

Source: HKOI judge, Team Formation Test (judge.hkoi.org/task/T2622). C++20 function task; template/grader zip `chess.zip`.

## Problem

Implement `vector<int> chess_tournament(int N, int R)` returning the top R players in exact rating order. Ratings are a hidden permutation; the only information source is `play_round(vector<pair<int,int>> matches)`, which plays a round of pairwise-disjoint games simultaneously and returns the winners (the higher-rated player always wins). At most 150 rounds may be called. Subtasks: N=8, R=2 (30 pts; full marks at ≤ 4 rounds) and N=4096, R=8 (70 pts; full marks at ≤ 19 rounds). The sample grader (N=8, R=2) prints "Accepted: 4".

## Answer

Single-elimination bracket (ceil(log2 N) rounds, byes for odd fields) produces rank 1. Every match result is recorded in a win DAG with bitset transitive closure, so any pair whose order is already implied is never replayed.

For each player y, the players y has beaten are kept in a *ladder*: scanning the victims in arrival order it maintains, per prefix, the strongest victim C and the second strongest S. The ladder's one or two unresolved comparisons are played in parallel with the bracket (victims are free while y plays on), prioritising players still alive in the bracket — so when the bracket ends, the champion's strongest victim is already known and rank 2 costs one extra round.

After that, ranks are extracted from a pool: the union of the already-extracted players' victim lists, each list frozen at its owner's extraction moment. (This is complete: the true next rank's bracket conqueror is always already extracted, so that player is in the conqueror's list.) A pool member is extracted as soon as recorded results prove it is the pool maximum — it must be known to be above every other list's champion, where a list whose champion is still unresolved can be bypassed if the candidate is known to be above the list's owner, or above everything that list's champion could still turn out to be. Champions' knockout matches and unresolved pairs among plausible champions (list champions, blocked lists' possible champions, known successors) are scheduled each round to keep the proof chain short.

Verified: zip sample grader prints "Accepted: 4". Own harness with fixed permutations: (8,2) uses exactly 4 rounds in 200 random and 30 lazy-adversary trials; (4096,8) over 60 random permutations has median ≈ 19–20 rounds and worst 25 (structured permutations: worst 21) — so the ≤ 19 full-marks line for subtask 2 is met on typical permutations but not in the observed worst case; the answer is always correct and far below the 150-round cap. Correctness also verified for many other sizes, including R = N and R = 1, and against an adaptive adversary that answers each match against the algorithm's apparent favourite subject to consistency.
