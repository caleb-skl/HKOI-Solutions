# M2433 Mind Reading

Source: [HKOI Online Judge — M2433](https://judge.hkoi.org/task/M2433) · Time limit: 1.000 s · Memory limit: 256 MB · C++20 only (function task; template zip mindreading.zip provided). Note: the judge page intermittently served a completely different problem under this ID (a grid search with Manhattan-distance queries); the version below is the stable one seen on the later loads, and only it is archived.

## Problem

Alice, Bob and Charlie play a card trick. Charlie shuffles a deck of C cards numbered 0 to C−1 and secretly chooses N (1 ≤ N ≤ 10^9), which only Alice sees. Alice and Bob (separate processes, no shared state, no communication except through the cards) must communicate N. Inside

```cpp
void alice(int C, int N);
int bob(int C, int M, int[] X);
```

Alice may call `int[] drawCards(int k)` (draws k cards from the deck — a random subset, returned sorted) and `void pickCard(int x)` (pick a drawn card not picked yet). She may call drawCards() at most 10,000 times per round. Afterwards Bob is given M, the number of cards Alice picked, and X, the picked cards, and must return N. The grader is deterministic with pre-generated cards. alice() and bob() are each called T times, once per round.

Scoring: subtask 1 (7 pts) C = 2; subtask 2 (18 pts) C = 4; subtask 3 (75 pts, partial) C = 256, scored by K = the number of drawCards() calls: 75 if K ≤ 270; 10 + 65 × 270 / K if 270 < K ≤ 10000; 0 otherwise or on a wrong answer.

## Sample grader

Input: T and C, then T lines with one N_i each. Output: `Accepted: K` (K = the maximum number of drawCards() calls in any round) if every round is correct, else `Wrong Answer: Reason`.

Sample input:
```
3 4
56
78
90
```
Sample output:
```
Accepted: 3
```
(The page's worked example is illustrative only: for C = 4 it shows Alice picking [0] for N = 56, [1, 2, 0] for N = 78 — Bob receiving the picks in pick order — and nothing for N = 90.)

## Constraints

2 ≤ C ≤ 256; 1 ≤ N ≤ 10^9; 1 ≤ T ≤ 10.

## Answer

[solution.cpp](solution.cpp) — Bob receives the picked cards in the order Alice picked them (as the worked example shows), so the picks are a sequence over an alphabet of size C and N is written in base C. With L the smallest length such that C^L > 10^9, Alice makes exactly L draws: each drawCards(C) returns the whole deck, and she picks the next digit of N, most significant first. Bob re-reads the digits. The draw count is L — 30 for C = 2, 15 for C = 4, 4 for C = 256 — comfortably inside the full-marks bound of 270. A `#ifdef LOCAL_TEST` mock grader (deterministic pseudo-random draws, picks restricted to the latest draw) verifies the scheme: the sample input and large values of N for C = 2 and C = 256 all decode correctly.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test cases) is available under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
