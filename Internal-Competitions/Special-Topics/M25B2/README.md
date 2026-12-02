# M25B2 Lockpicking

Source: [HKOI Online Judge — M25B2](https://judge.hkoi.org/task/M25B2) · Function task (C++20) · Time limit 1.000 s · Memory limit 256 MB · Special Topics (IOI 2023, CC BY 3.0).

## Problem

A lock is a finite automaton with N states (2 ≤ N ≤ 150): state i outputs bit A[i] and moves to S[i][b] on reading bit b. Implement `construct_card(N, A, S)`, which must call `define_states(M, B, T, j0)` exactly once (1 ≤ M ≤ 50000) to build a keycard automaton. In verification, lock and card exchange bits for 10⁷ steps starting from an ARBITRARY lock initial state; a step where the two output bits differ is an error, and reaching K errors fails. The general constraints say K = N (subtask 3 prints K = N/2, contradicting the general line).

Sample: the lock A = [0, 1], S = [[1, 1], [0, 0]] with K = 2 is opened by the printed 2-state card.

## Answer

[solution.cpp](solution.cpp). Subset construction: a card state is the belief set of lock states the lock could currently be in (over all initial states, given the observations so far). The card outputs the majority bit of A over the belief; on observing a, the belief becomes {S[i][b] : i in belief, A[i] = a}. A wrong output eliminates the whole majority side, so the belief at least halves with each error — at most ⌊log₂ N⌋ + 1 ≤ 8 errors ever, after which the belief is a singleton and the card mirrors the lock exactly. The reachable beliefs are few (≤ 61 states in testing, ~2N on random locks with N = 150). Verified with a mock grader built to the sample-grader protocol: the sample and example locks, 60 random locks and 4 structured locks, simulating every initial state to cycle detection — worst observed error count 4.

---
*Statement summarised from the task page. Copyright IOI 2023 organizer / Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution 3.0 Unported licence.*
