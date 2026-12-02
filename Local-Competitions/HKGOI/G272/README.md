# G272 — Uno Overload

Source: HKGOI, Local Competitions (https://judge.hkoi.org/task/G272). Time limit 1.000 s, memory 256 MB. (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

Alice, Bob and Charlie take turns in cyclic order starting from a named player. On their turn a player who still holds a +2 card plays it (the counter grows by 2); the first player whose turn arrives with no +2 cards left must draw the whole counter. Given each player's initial +2 count (up to 10⁹), name the first player forced to draw and how many cards they draw.

## Answer

`solution.cpp` (C++20). If player i's turns fall at offset o_i (mod 3) from the start and they hold c_i cards, they run out at turn o_i + 3c_i. The game ends at the smallest such turn t*, that player draws, and the counter is 2t* since every earlier turn added 2. O(1) — no simulation of up to 3×10⁹ turns.

## Verification

Both samples reproduced. 300 random small games match a turn-by-turn simulation, including zero counts and every starting player.
