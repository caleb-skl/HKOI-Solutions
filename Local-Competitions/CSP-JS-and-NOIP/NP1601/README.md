# NP1601 買鉛筆 (Buying Pencils)

Source: CSP-JS-and-NOIP group, NP1601. (The problem statement is © China Computer Federation.)
Problem page: https://judge.hkoi.org/task/NP1601 — file I/O: `pencil.in` / `pencil.out`. Limits: 1 s, 512 MB.

## Problem

At least $n$ pencils are needed. The shop sells three pack types, each described by its pack size and price; packs cannot be split, only one pack type may be bought, and stock is unlimited. Minimise the money spent. All seven input numbers are at most $10^4$.

Samples: $n = 57$ with packs $(2, 2), (50, 30), (30, 27)$ gives 54; two further samples give 18407 and 89991.

## Answer

For each pack type, buy $\lceil n / \text{size} \rceil$ packs and pay that many times the price; output the minimum of the three.

Verification: all three samples reproduce (each pack type's cost was recomputed by hand from the printed explanations).
