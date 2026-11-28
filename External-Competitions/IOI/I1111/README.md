# I1111 - Tropical Garden

Source: HKOI Judge — IOI 2011 "Tropical Garden" (External Competitions / IOI)

## Problem

A park has N fountains joined by M trails, each trail joining two fountains; trails are numbered 0 to M-1 by beauty (0 is the most beautiful). A tourist at a fountain follows this rule: they take the most beautiful trail at the fountain, except the trail they have just arrived on; if that was the only trail, they go back along it. (The page phrases the rule as "the most beautiful trail not taken before", but its own sample route (1, 2, 1, 0) reuses trail 0 at fountain 2, so the rule above — never go straight back unless forced — is the one the samples follow.) A route is determined by its starting fountain. Given the restaurant's fountain P and Q query values G[i], for each query output the number of starting fountains whose route is at P after exactly G[i] trails.

## Input

The first line gives N, M and P (note: the third value is P, the restaurant's fountain — one served version of the page mislabels it in the prose, but the samples confirm it). Then M lines give the trails' endpoints. Then a line gives Q, and a line gives the Q values G[i].

## Output

For each query, one line with the number of routes of that length ending at P. No modulo is applied (the count never exceeds N).

## Samples

Input:

```
6 6 0
1 2
0 1
0 3
3 4
4 5
1 5
1
3
```

Output:

```
2
```

Input:

```
5 5 2
1 0
1 2
3 2
1 3
4 2
2
3 1
```

Output:

```
1
2
```

## Constraints

N, M up to 150,000; Q up to 2,000; 0 <= G[i] <= 10^9.

## Answer

See `solution.py`. The walk is modelled as a function on the 2M directed trails; each starting fountain contributes its most beautiful outgoing trail as an initial state. The functional graph splits into cycles with trees feeding in: tree states are answered by counting initial states at exact depths in the reverse tree, and cycle states by periodic counting over the cycle's entry points (position, distance, weight). Verified against direct walk simulation on random small graphs for all lengths 0 to 15.

---
Statement summary based on the HKOI Judge task page. Copyright IOI 2011 organizer. Licensed under the Creative Commons Attribution 3.0 Unported licence. The task statement may have been modified.
