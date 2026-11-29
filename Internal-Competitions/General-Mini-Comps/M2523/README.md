# M2523 Exciting Auction

Source: [HKOI Online Judge — M2523](https://judge.hkoi.org/task/M2523) · Time limit: 2.000 s · Memory limit: 256 MB

## Problem

There are N bidders; bidder i has a secret K-bit value V_i. The auctioneer reveals the bits of all bids one bit position at a time, in an order of their choosing (one step reveals one bit position — the j-th most significant bit — of every bid). Each bidder knows their own value and sees every revealed bit. When a bit is revealed, every bidder who can then determine that their bid is definitely not the highest withdraws (a bidder who could still tie for the highest stays). If exactly x bidders withdraw at a step, the excitement increases by E_x. Choose the reveal order to maximise the total excitement.

(The page also served a different statement on its first loads — bidders with budgets bidding for items, maximising revenue — whose own first sample contradicts its rules (the bids as printed would earn 201, not the printed 101); it is not archived beyond this note. Two constraint sets were also seen for the statement above; the looser one — N ≤ 5×10^5, K ≤ 22, E_i ≤ 10^6 — is listed second below.)

## Input

First line: N K. Second line: V_1 … V_N. Third line: E_1 … E_N.

## Output

One integer: the maximum total excitement.

## Samples

Input:
```
4 3
4 4 5 7
1 2 2 3
```
Output:
```
3
```
(Reveal the most significant bit (all 1s, nobody withdraws), then the least significant bit (bidders 1 and 2 withdraw, +E_2 = 2), then the middle bit (bidder 3 withdraws, +E_1 = 1).)

Input:
```
3 2
1 2 3
1 100 100
```
Output:
```
100
```
(Reveal the least significant bit first: the bits are 1, 0, 1 and nobody can rule themselves out — bidder 1 might still tie at 1. Then reveal the most significant bit: bidders 1 and 2 both withdraw together, +E_2 = 100.)

## Constraints

Set seen on most loads: 1 ≤ N ≤ 10^5, 1 ≤ K ≤ 18, 0 ≤ V_i < 2^K, 1 ≤ E_i ≤ 10^9. Subtasks: (1) 11 pts, N ≤ 10, K ≤ 4, E_i ≤ 10; (2) 13 pts, N ≤ 10, K ≤ 4; (3) 11 pts, N ≤ 100, K ≤ 8; (4) 19 pts, all E_i equal; (5) 14 pts, E non-decreasing; (6) 32 pts, no additional constraints.
Set seen once: 2 ≤ N ≤ 5×10^5, 2 ≤ K ≤ 22, 1 ≤ E_i ≤ 10^6. Subtasks: (1) 17 pts, N = 3; (2) 9 pts, N ≤ 100, K ≤ 7; (3) 25 pts, N ≤ 2000, K ≤ 11; (4) 25 pts, K ≤ 15; (5) 24 pts, no additional constraints.

## Answer

[solution.cpp](solution.cpp) — After any set R of revealed positions, bidder i is still in exactly when V_i ≥ max_j (V_j AND R): they can prove they are beaten exactly when some bid's revealed bits alone already exceed their value. So the withdrawals caused by adding a bit depend only on the set R, and the answer is a DP over subsets of bit positions, gaining E[alive(R) − alive(R ∪ {bit})] per step. alive(R) for all 2^K sets comes from two SOS DPs (which submasks occur in some bid, then the largest submask of R that occurs), plus suffix counts of the bid values. Verified on both samples and against a literal simulation of the withdrawal rule (enumerating all completions of the unrevealed bits) on random small cases.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test cases) is available under a Creative Commons Attribution-ShareAlike 4.0 International licence.*
