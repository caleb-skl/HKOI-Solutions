# NP1804 對稱二叉樹 (Symmetric Binary Tree)

Source: CSP-JS-and-NOIP group, NP1804. (The problem statement is © China Computer Federation.)
Problem page: https://judge.hkoi.org/task/NP1804 — file I/O: `tree.in` / `tree.out`. Limits: 1 s, 512 MB.

## Problem

A rooted binary tree with root 1; node $i$ has weight $v_i$ and left/right children $l_i, r_i$ ($-1$ = none). A tree is *symmetric* if swapping the left and right subtrees of every node leaves the tree unchanged — mirror symmetry in both structure and weights. Print the number of nodes in the largest symmetric subtree (a subtree is a node together with all its descendants). ($n \le 10^6$; $1 \le v_i \le 1000$.)

Samples: → 1 and → 3. In sample 2 the decisive detail is node 6 having children $(-1, 2)$: that single right child breaks the symmetry of node 10's subtree, leaving node 7's 3-node subtree as the largest.

## Answer

One iterative postorder computes two hashes per node:

- $H(u) = \text{mix}(v_u, H(L), H(R))$ — the subtree's own hash,
- $M(u) = \text{mix}(v_u, M(R), M(L))$ — the hash of its mirror image.

Subtree $u$ is symmetric iff $H(u) = M(u)$; the answer is the largest subtree size among symmetric nodes. $O(n)$ time and memory.

The mixer matters: a purely linear combine ($v_u A + H(L) B + H(R) C + D \bmod 2^{64}$) is **not** safe — subtree/mirror differences can cancel algebraically (a 5-node counterexample with a weight-3 leaf mirrored against a weight-2 leaf hashed equal during testing). The filed code wraps every combine in splitmix64, after which no collision appeared.

Verification: both samples reproduce; a brute-force recursive mirror check on 300 random trees agreed on every node, 0 failures.
