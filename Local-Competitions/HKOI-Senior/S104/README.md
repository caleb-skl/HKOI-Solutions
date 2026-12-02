# S104 — OI Football Team

Source: HKOI Senior, Local Competitions (https://judge.hkoi.org/task/S104). Time limit 1.000 s, memory 256 MB. (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

N players practise passing. The ball starts with player 1. In each round the holder makes K passes, then passes to the nearest remaining player and leaves; the recipient starts the next round. Last remaining player wins — output his number.

## Answer

`solution.cpp` (C++20). The sample's pass sequence (1→5 farthest, 5→2 nearest, 2→1 farthest) shows the passes within a round alternate farthest (odd passes) and nearest (even passes) — the story's "long pass and short pass"; the statement's prose alone does not say this. Within a round the alive set is fixed, so the walk lives on (holder, parity) states — at most 2N — and cycles are skipped arithmetically, making K up to 50,000 cheap. The page states no tie-break; ties go to the smaller player number.

## Verification

The sample gives 2, matching the page's own play-by-play. 200 random small cases match a naive pass-by-pass simulation.
