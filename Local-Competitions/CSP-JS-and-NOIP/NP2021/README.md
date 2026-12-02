# NP2021 — 排水系統 (Drainage System)

Source: CSP-J/S & NOIP, Local Competitions (https://judge.hkoi.org/task/NP2021). Time limit 1.000 s, memory 512 MB. File I/O: read from water.in, write to water.out. (The problem statement is © China Computer Federation.)

## Problem

A DAG of n ≤ 10⁵ nodes; nodes 1..m (m ≤ 10) are inlets with no incoming pipes, each receiving 1 tonne of water. Water entering a node splits equally among its outgoing pipes (out-degree ≤ 5). Every inlet-to-outlet path passes through at most 10 intermediate nodes. For every sink (final outlet), in increasing order, output its total discharge as a reduced fraction `p q`.

## Answer

`solution.cpp` (C++17). Kahn topological order; each node's amount is an exact fraction pushed to its children. The path-length and out-degree bounds make every denominator 5-smooth and dividing 2²²·3¹¹·5¹¹, and every node's total is at most m ≤ 10, so reduced-fraction arithmetic in `__int128` stays in range (the numerator in an addition is bounded via p ≤ 10q on both sides).

## Verification

The sample reproduces. Checked against a Python `fractions` simulation on 300 random small DAGs — 0 mismatches.
