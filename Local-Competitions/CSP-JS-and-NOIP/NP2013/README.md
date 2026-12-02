# NP2013 函數調用 (Function Calls)

Source: CSP-JS-and-NOIP group, NP2013. (The problem statement is © China Computer Federation.)
Problem page: https://judge.hkoi.org/task/NP2013 — file I/O: `call.in` / `call.out`. Limits: 2 s, 256 MB.

## Problem

An array $a_1, \dots, a_n$ is maintained by $m$ functions of three types: (1) add $V_j$ to the single element $a[P_j]$; (2) multiply every element by $V_j$; (3) call a list of other functions in order (the call graph is guaranteed acyclic). A sequence of $Q$ function numbers is executed in order; output the final array modulo $998244353$. $n, m, Q \le 10^5$ and the total length of all call lists is at most $10^6$.

Samples: a three-function instance ends at `6 8 12`; a ten-element, eight-function instance ends at `36 282 108 144 180 216 504 288 324 360`.

## Answer

Every function is an affine map $a \mapsto \text{mul} \cdot a + \text{add}$ with a scalar multiplier and a per-position add vector, so the work is to find each function's multiplier and the total weight of its own operation, without expanding any call.

1. **Multipliers.** $\text{mul}[j]$ is $V_j$ for type 2, 1 for type 1, and the product of the children's multipliers for type 3 — computed in reverse topological order of the call DAG.
2. **Weights.** $\text{acc}[j]$ = the sum, over all executions of $j$, of the product of all multipliers applied after that execution. Seed it from the top-level sequence read backwards with a running suffix product (each occurrence of $f$ gains the current suffix; then the suffix absorbs $\text{mul}[f]$). Then propagate from callers to callees in topological order: a call site gains $\text{acc}[\text{caller}]$ times the product of the multipliers of the siblings called *after* it inside the caller (precomputed suffix products per call list).
3. **Apply.** Scale the initial array by the grand product of the sequence's multipliers, then for each type-1 function $j$ add $V_j \cdot \text{acc}[j]$ at $P_j$. All arithmetic is modulo $998244353$.

Verification: both samples reproduce, including every intermediate array in the first sample's explanation; 200 random small function systems matched a direct recursive simulation.
