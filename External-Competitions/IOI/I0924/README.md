# I0924 - Salesman

Source: HKOI Judge — IOI 2009 "Salesman" (External Competitions / IOI). Time limit 1.000 s; memory limit 32 MB.

## Problem (model forced by the page's sample)

N fairs are held along a river; fair i takes place at time T_i at location L_i and pays M_i. The salesman starts at location S, must return to S at the end, travels at speed 1 (upstream cost U per metre, downstream cost D per metre), and wants to maximise the money earned minus the travel costs (or 0 by staying home).

The page's prose says he may visit a fair if he "arrives at its location at a time that is at most T_i", but its own sample refutes that reading: fair 1 is 20 metres from S with T_1 = 2, yet the sample route visits it first. The reading consistent with the sample is that each fair is an event at time T_i: visits happen in increasing T_i, and consecutive visits i -> j need |L_i - L_j| <= T_j - T_i. He may set out early enough to reach his first fair (there is no start-time constraint), but every leg is paid, including S -> first fair and last fair -> S. Under this reading the sample's other two fairs are excluded by time, not by money — fair 4 (T = 5, L = 120) would need 40 <= 5 - 2 = 3 after fair 1, and fair 2 (T = 20, L = 125) would need 50 <= 20 - 10 = 10 after fair 3 — which is exactly why the note's route is optimal. (The story also says S is downstream of all fairs, although the sample has fairs downstream of S; the model does not rely on that.)

## Sample

Input:

```
4 5 3 100
2 80 100
20 125 130
10 75 150
5 120 110
```

Output: `50` (visit fairs 1 and 3: 100 - 100 + 150 - 25 - 75).

Constraints: 1 <= N <= 500,000; 1 <= U, D <= 10,000; T_i, L_i, S up to 10^9; 1 <= M_i <= 10,000.

## Answer

See `solution.py`: DP over fairs in time order, dp[i] = M_i + max(-leg(S, L_i), max over feasible j of dp[j] - leg(L_j, L_i)), with feasibility |dL| <= dT tested via p = L - T and q = L + T (p_i <= p_j and q_j <= q_i); fairs sharing (T, L) are merged. The answer is max(0, dp[i] - leg(L_i, S)). Verified on the sample and against brute force over visit sequences on hundreds of small cases. This implementation is O(N^2); the stated limits would need a CDQ/segment-tree version of the same recurrence.

---
Statement summary based on the HKOI Judge task page. Copyright IOI organizer. Task used under fair use as a license was not specified.
