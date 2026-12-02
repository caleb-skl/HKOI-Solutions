# PL23I Ideal Cutting

Source: La-Salle-Pui-Ching-PC group, PL23I. (The problem statement is © La Salle-Pui Ching Programming Challenge.)
Problem page: https://judge.hkoi.org/task/PL23I — standard I/O. Limits: 0.5 s, 256 MB.

## Problem

A convex polygon with $N$ vertices ($3 \le N \le 100$, coordinates integers with $|x|, |y| \le 1000$) is given counter-clockwise. A triangulation divides it into $N-2$ triangles. The variance of a triangulation is $\frac{1}{N-2}\sum_i (s_i - \bar s)^2$ over its triangle areas $s_i$. Print the minimum possible variance (absolute or relative error $10^{-6}$ allowed).

Samples:

- $(0,0), (4,0), (4,1), (2,2)$ → `0.2500000000`
- $(0,0), (4,0), (4,2), (2,3)$ → `0.0000000000`

(The rendered page prints 10 decimal places; text extraction drops the trailing zeros.)

## Answer

The mean area $\bar s$ is the same for every triangulation — it is the polygon's area divided by $N-2$ — so minimising the variance is the same as minimising $\sum_i s_i^2$. Work with doubled areas $A_i = 2s_i$, which are integers for integer coordinates. The classic interval DP over the vertex chain,

$$dp[i][j] = \min_{i<k<j} \bigl(dp[i][k] + dp[k][j] + A(i,k,j)^2\bigr),$$

gives the minimum of $\sum A_i^2$ in $O(N^3)$. The answer is then

$$\text{var} = \frac{\sum A_i^2}{4(N-2)} - \left(\frac{A_{\text{total}}}{2(N-2)}\right)^2,$$

computed in `long double`.

Verification: both samples reproduce; checked against exhaustive enumeration of all triangulations on 60 random convex polygons (points on a parabola, $N \le 9$), 0 mismatches.
