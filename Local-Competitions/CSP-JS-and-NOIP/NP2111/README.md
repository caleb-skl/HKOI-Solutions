# NP2111 — 廊橋分配 (airport)

Source: CSP-J/S & NOIP, Local Competitions (https://judge.hkoi.org/task/NP2111). Time limit 1.000 s, memory 512 MB. File I/O: read from airport.in, write to airport.out. (The problem statement is © China Computer Federation.)

## Problem

An airport has n jet bridges split between a domestic zone and an international zone. Each of m₁ domestic and m₂ international flights (m₁ + m₂ ≤ 10⁵, all arrival/departure times distinct) uses its zone's bridges first-come-first-served: a flight takes a bridge if one is free at its arrival, otherwise it uses a remote stand. Choose the split to maximise the total number of flights that get a bridge.

## Answer

`solution.cpp` (C++17). For one zone, process flights in arrival order and give each flight the smallest bridge index free at its arrival (its *layer*, computed with two heaps). With k bridges, FCFS parks exactly the flights with layer ≤ k: if layer_i ≤ k, the layers of the flights present at its arrival are all distinct and miss layer_i, so fewer than k bridges are busy; if layer_i > k, layers 1…k are all present and busy. Hence f(k) = #{layer ≤ k} for each zone, and the answer is max over k of f₁(k) + f₂(n − k).

## Verification

Both samples reproduce. 300 random small cases against a direct per-split FCFS simulation: 0 mismatches. m = 10⁵ runs in 0.05 s.
