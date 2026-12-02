# PL16E — Bacteria Experiment

Source: La Salle–Pui Ching P.C., Local Competitions (https://judge.hkoi.org/task/PL16E). Time limit 2.000 s, memory 256 MB. (The problem statement is © La Salle-Pui Ching Programming Challenge.) This is a statistical classification task: the judge accepts a solution with at least 95% accuracy. The group list title matches the page title here.

## Problem

Two bacteria grow by uniform attachment (each new cell attaches to a uniformly random existing cell — a random recursive tree) from fixed 10-cell seeds: Lninelus from the star K1,9, Rbaselus from the path P10. Given T ≈ 900–1000 unlabelled trees of n = 1000 nodes each (labels shuffled), classify each as L or R.

## Answer

`solution.cpp` (C++20) is a likelihood classifier. For a fixed unlabelled tree T, the number of growth histories from a seed set S (10 connected nodes) is (n−10)! / Π_{v∉S} sub_S(v), where sub_S(v) is the size of v's branch away from S. Grouping by edges, Π sub_S(v) equals the product over non-internal edges of the side away from S; writing x_e = min side of e, the history count of S is, up to a factor common to both seeds, Π_{e internal to S} x_e. (The remaining per-edge "penalty" terms — incurred when S lies in the smaller side of an edge — are dropped; simulation shows the approximation is more than sufficient.) The solution therefore compares the total weights of all seed embeddings: StarLik = Σ over centres c of the 9th elementary symmetric sum of the incident x_e (choosing the star's 9 arms), and PathLik = Σ over all 9-edge paths of Π x_e (a tree DP over downward path products). It classifies L iff log PathLik − log StarLik < 12, with the degenerate cases StarLik = 0 → R and PathLik = 0 → L forced.

## Verification

The sample (n = 15) is reproduced exactly (R, L, R — via the degenerate cases). The threshold 12 was calibrated by Monte Carlo simulation of the growth process: 98.75% accuracy at n = 1000 over 800 simulated trees, and 99.0% (198/200) on a separate simulated judge run with shuffled labels, comfortably above the 95% bar.
