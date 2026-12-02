# PL22K — Karaoke

Source: La Salle-Pui Ching P.C., Local Competitions (https://judge.hkoi.org/task/PL22K). Time limit 0.500 s, memory 256 MB. Standard input/output. (The problem statement is © La Salle-Pui Ching Programming Challenge.)

## Problem

The karaoke screen locks exactly `T` seconds after you enter (`1 ≤ T ≤ 10¹⁸`). Once locked, no new song may start, though a song already playing finishes. You start singing immediately, with no idle time between songs: you play some additional songs back-to-back, then your Golden Song (768 seconds) as the last song — it too must start before the lock. The three additional songs have lengths `A, B, C` (`0 ≤ A, B, C ≤ 10⁹`). Maximise the total singing time: the additional songs' lengths plus 768.

### Samples

Input: `601 180 210 300` → Output: `1368`.

Input: `3 200 200 200` → Output: `768`.

## Answer

`solution.cpp` (C++17). The Golden Song must start by time `T − 1`, so the additional plays may total at most `T − 1` seconds; the solution tries every play-count combination `(x, y, z)` with `x + y + z ≤ 3` and outputs the best total plus 768.

**Statement/sample discrepancy (in the page itself).** The printed statement says "You cannot play the same song twice", yet sample 1's own printed explanation reaches its 600-second prefix as `180 + 210 + 210` — the 210-second song played twice — and the printed output is `1368 = 600 + 768`. Under a strict distinct-songs reading the best prefix within 600 seconds would be `300 + 210 = 510`, giving 1278, and no distinct-song schedule attains 1368. Following the archive policy that the samples govern, the filed solution allows up to 3 additional plays, each play independently choosing any of `A, B, C` (repetition allowed), which reproduces both samples; the distinct-songs reading is recorded here for reference.

## Verification

Both samples reproduce (1368; 768).
