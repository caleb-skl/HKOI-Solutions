# NP1712 時間複雜度 (Time Complexity)

Source: CSP-JS-and-NOIP group, NP1712. (The problem statement is © China Computer Federation.)
Problem page: https://judge.hkoi.org/task/NP1712 — file I/O: `complexity.in` / `complexity.out`. Limits: 1 s, 256 MB.

## Problem

Each of $t \le 10$ programmes in the toy language A++ consists of loop headers `F i x y` and closers `E` ($L \le 100$ lines, nesting allowed). `F i x y` creates variable $i$ (an error if $i$ duplicates a live variable), initialises it to $x$, and iterates the body while $i \le y$, incrementing $i$ each round. The bounds $x, y$ are positive integers $< 100$ or the scale variable $n$ (with $n \gg 100$). Given the claimed complexity — `O(1)` or `O(n^w)`, where `O` means $\Theta$ — output `Yes` if it equals the true complexity, `No` if not, and `ERR` if the programme has a syntax error. The only errors are unmatched `F`/`E` and a duplicated live variable; errors count even inside loop bodies that never execute.

Sample: eight programmes give `Yes, Yes, ERR, Yes, No, Yes, Yes, ERR`.

## Answer

Walk the lines with a stack of open loops. A loop's iteration count, with symbolic $n$: constant bounds $a$ to $b$ give $\Theta(1)$ if $a \le b$ and **zero** iterations if $a > b$ (the loop is *dead*: its whole subtree contributes nothing); $a$ to $n$ gives $\Theta(n)$; $n$ to a constant is dead; $n$ to $n$ gives exactly one iteration, $\Theta(1)$. The programme's exponent is the maximum, over all nesting paths, of the sum of the $\Theta(n)$-factors of non-dead loops on the path. Duplicated live variables and unmatched closers are flagged during the same walk regardless of deadness, and any error dominates the answer.

Verification: the sample reproduces exactly, including the two subtle cases — a programme whose inner loop is dead under a live outer loop (exponent 1), and one whose outer loop is dead, making its whole body contribute nothing (exponent 0).
