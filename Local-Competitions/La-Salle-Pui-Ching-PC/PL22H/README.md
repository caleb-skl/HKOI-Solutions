# PL22H — HDL Shipping Service

Source: La Salle-Pui Ching P.C., Local Competitions (https://judge.hkoi.org/task/PL22H). Time limit 4.000 s, memory 256 MB. Standard input/output. (The problem statement is © La Salle-Pui Ching Programming Challenge.)

## Problem

A directed network has N ≤ 10⁵ stations and M ≤ 2·10⁵ routes with travel times D_i. P ≤ 50 gift locations hold stocks A_i; Q ≤ 50 receive locations need B_i gifts each; the headquarter at Z has unlimited stock, but gifts sent from it take twice as long on every route (2·D_i). Routes carry unlimited gifts at once. Find the earliest day by which every receive location has its quota, or −1 if impossible.

## Answer

`solution.cpp` (C++17). Travel times are shortest paths: one Dijkstra per gift location with normal weights, and one from Z with doubled weights (equivalent to doubling the distances). For a candidate deadline T, feasibility is a bipartite transportation problem — sources (stocks, HQ infinite) to sinks (demands), with an edge whenever the travel time is at most T — decided by Dinic max flow against the total demand. The optimum is one of the finitely many source-to-sink travel times (≤ 51·50 values), so binary search over the sorted candidates; if the largest candidate is infeasible the answer is −1.

## Verification

Both samples reproduce (8, and −1 for the unreachable sink). Checked against an independently implemented Python max-flow feasibility search on 200 random small networks — 0 mismatches.
