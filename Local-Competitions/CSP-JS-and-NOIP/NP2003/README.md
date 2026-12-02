# NP2003 表達式 (Expression)

Source: CSP-JS-and-NOIP group, NP2003. (The problem statement is © China Computer Federation.)
Problem page: https://judge.hkoi.org/task/NP2003 — standard I/O. Limits: 1 s, 256 MB.

## Problem

A Boolean expression over variables $x_1, \dots, x_n$, each occurring **exactly once**, is given in postfix form with operators `&` (AND), `|` (OR) and `!` (NOT), tokens separated by spaces. Given initial 0/1 values, answer $q$ independent queries: flip one variable (temporarily — queries do not accumulate) and output the value of the whole expression. $|s| \le 10^6$, $n \le 10^5$, $q \le 10^5$.

Note: the page's postfix definition item 3 omits the `!` (it reads "if $E$ is of the form $E_1$…"); the samples and the rest of the statement make clear it means $!E_1$.

Samples: `x1 x2 & x3 |` with values $1, 0, 1$ answers flips of $x_1, x_2, x_3$ with $1, 1, 0$; a five-variable sample answers $0, 1, 1$.

## Answer

Build the expression tree from the postfix stream (children are always created before their parent, so node values fall out in creation order), evaluate it once, then propagate a boolean *affects* flag from the root downwards: the root affects itself; at an AND node a child is marked iff the other child's value is 1; at an OR node iff the other child's value is 0; NOT passes the flag through. Flipping $x_i$ flips the whole expression iff $x_i$'s leaf is marked, so each query is answered in $O(1)$: the root value, inverted iff the leaf is marked.

Verification: both samples reproduce; 300 random expressions (each variable used once, random NOT placement) matched per-query brute-force evaluation.
