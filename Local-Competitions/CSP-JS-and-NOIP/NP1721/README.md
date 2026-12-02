# NP1721 奶酪 (Cheese)

Source: CSP-JS-and-NOIP group, NP1721. (The problem statement is © China Computer Federation.)
Problem page: https://judge.hkoi.org/task/NP1721 — file I/O: `cheese.in` / `cheese.out`. Limits: 1 s, 256 MB.

## Problem

A cheese slab spans $0 \le z \le h$ (unbounded in $x, y$) and contains $n \le 1000$ spherical holes of radius $r$ with given centres. Two holes connect when they touch or intersect (centre distance $\le 2r$); a hole connects to the bottom face when $z - r \le 0$ and to the top face when $z + r \ge h$. For each of $T$ test cases, decide whether a chain of holes connects the bottom face to the top face (`Yes` / `No`). Coordinates and $h, r$ reach $10^9$.

Sample: three cases give `Yes`, `No`, `Yes`.

## Answer

Union–find over the holes plus one virtual node for each face: union holes whose squared centre distance is at most $(2r)^2$, union each hole with the bottom node when $z - r \le 0$ and with the top node when $z + r \ge h$, then compare the two face nodes' roots. Squared distances are computed in `__int128`, since with coordinates up to $10^9$ the sum of three squared differences reaches $\approx 1.2 \times 10^{19}$, beyond `int64`.

Verification: the sample reproduces.
