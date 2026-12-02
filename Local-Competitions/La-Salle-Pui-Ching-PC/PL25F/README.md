# PL25F Faster Route

Source: La-Salle-Pui-Ching-PC group, PL25F. (The problem statement is © the organiser, CC BY-SA 4.0.)
Problem page: https://judge.hkoi.org/task/PL25F — standard I/O. Limits: 0.5 s, 256 MB.

## Problem

PCMS and LSC face each other across one road, with a pedestrian crossing (and traffic light) at each end. Crossing takes 1 unit of time; walking the road takes $C$. The PCMS light is red for $A$ units then green for $A$ units, alternating, and turned from green to red at time 0; the LSC light is the same with $B$ in place of $A$. Alice crosses at PCMS first, then walks to LSC; Bob walks first, then crosses at LSC. Count the pairs $(u, v)$ with $0 \le u \le U$, $0 \le v \le V$ such that Alice starts at time $u$, Bob starts at time $v$, and whoever starts strictly later arrives at LSC strictly earlier. $A, B \le 10^5$; $C, U, V \le 10^9$; up to $T = 100$ test cases with $\sum (A + B) \le 2 \times 10^5$.

Samples: $(3, 2, 2, 5, 5) \to 2$ (the pairs $(0,1)$ and $(3,2)$), plus seven further cases with answers up to $\approx 1.2 \times 10^{11}$.

## Answer

Write $\alpha(u)$ for Alice's wait when she reaches the PCMS crossing at time $u$ ($\alpha(u) = A - (u \bmod 2A)$ if $u \bmod 2A < A$, else 0), and $\beta(v)$ for Bob's wait at the LSC crossing when he starts at $v$. Arrivals are $f(u) = u + \alpha(u) + 1 + C$ and $g(v) = v + \beta(v) + 1 + C$, and the $1 + C$ terms cancel in both comparisons, leaving two independent cases:

- $u > v$ and $f(u) < g(v)$, i.e. $\beta(v) - \alpha(u) > u - v$;
- $v > u$ and $g(v) < f(u)$, i.e. $\alpha(u) - \beta(v) > v - u$.

For fixed $v$, $p_A(u) = u + \alpha(u)$ is non-decreasing in $u$, so the admissible $u$ in case 1 form a prefix interval: $\text{term}_1(v) = \max(0, \min(U, R_A(v + \beta(v))) - v)$ where $R_A(T) = (T-1) - \text{pen}_A(T-1)$ and $\text{pen}_A(t) = (t \bmod 2A) + 1$ if $t \bmod 2A < A$ else 0. Away from the $U$ boundary (at most $B$ values of $v$, done directly) this is $\max(0, b - 1 - \text{pen}_A(v + b - 1))$ with $b = \beta(v)$. Summing over $v$ grouped by residue mod $2B$: the pen arguments run over a single residue coset modulo $2A$ (their residues mod $2\gcd(A, B)$ are constant, since $\sigma + \beta \equiv B - C$), the cycle length is $A / \gcd(A, B)$, full cycles are summed from one pen histogram, and the at most two distinct starting rotations (from $\lfloor (\sigma + C) / 2B \rfloor \in \{\lfloor C/2B \rfloor, \lfloor C/2B \rfloor + 1\}$) and two distinct tail lengths get their own histogram tables. Case 2 is symmetric, with pen arguments $u + \alpha(u) + C - 1 \equiv A + C - 1 \pmod{2B}$ — independent of the residue class — and cycle length $B / \gcd(A, B)$. Total $O(A + B)$ per test case.

Verification: all eight printed sample answers reproduce exactly, including $(2025, 20, 25, 20252025, 20262026) \to 10221041660$ and the five large Sample-2 cases; 600 random small cases ($A, B \le 60$, $U, V \le 120$) matched brute-force enumeration of all pairs.
