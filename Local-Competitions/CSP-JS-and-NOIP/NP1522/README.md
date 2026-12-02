# NP1522 子串 (Substring)

Source: CSP-JS-and-NOIP group, NP1522. (The problem statement is © China Computer Federation.)
Problem page: https://judge.hkoi.org/task/NP1522 — file I/O: `substring.in` / `substring.out`. Limits: 1 s, 128 MB.

## Problem

Given strings $A$ (length $n \le 1000$) and $B$ (length $m \le 200$) of lowercase letters, count the ways to choose exactly $k \le m$ non-empty, pairwise non-overlapping substrings of $A$ which, concatenated in their order of appearance, equal $B$. Choices differing only in position count as different. Output the count modulo $1\,000\,000\,007$.

Samples: with $A = \texttt{aabaab}$ and $B = \texttt{aab}$, the counts for $k = 1, 2, 3$ are $2$, $7$ and $7$.

## Answer

Let $f[t][i][j]$ be the number of ways to match the prefix $B[0..j)$ using $t$ substrings inside the prefix $A[0..i)$, and $dp[t][i][j]$ the same with the $t$-th substring ending exactly at $A[i-1]$. Then

$$dp[t][i][j] = [A[i-1] = B[j-1]] \cdot \bigl(dp[t][i-1][j-1] + f[t-1][i-1][j-1]\bigr), \qquad f[t][i][j] = f[t][i-1][j] + dp[t][i][j],$$

because the $t$-th substring either extends one character leftwards (the $dp$ term) or consists of the single character $A[i-1]$ (the $f[t-1]$ term). Two $t$-layers suffice; the answer is $f[k][n][m]$ in $O(k \cdot n \cdot m)$ time.

Verification: all three samples reproduce; 150 random small instances over a two-letter alphabet matched brute-force enumeration over all sets of $k$ intervals.
