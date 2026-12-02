# S183 — Desktop Icons

Source: HKOI Senior, Local Competitions (https://judge.hkoi.org/task/S183). Time limit 1.000 s, memory 256 MB. (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

An R × C desktop (R, C ≤ 80) holds N icons, each black or white with an importance value. There are K ≤ 100 wallpapers (black/white tile patterns). An icon is visible iff its colour differs from its slot's tile colour. Choose a wallpaper and rearrange the icons by dragging one icon at a time into an empty slot — at most 6400 drags — to maximise the total importance of visible icons. Output the maximum sum S, the wallpaper number, the drag count M, and the drags themselves. (A correct S with drags that do not achieve it still scores 40%; if N = R × C no drag is possible and M must be 0.) One transcription note: the samples as extracted show the first line as `1 1 2` for Samples 1–2, but Sample 2's drag targets row 2 and its wallpapers have two rows, so R = 2 there; the solver just follows the stated format.

## Answer

`solution.cpp` (C++20). For a fixed wallpaper with wT white tiles and bT black tiles, the optimum is the sum of the top min(#B, wT) black-icon values (they go on white tiles) plus the top min(#W, bT) white-icon values (on black tiles); the best wallpaper wins. If N = R × C the initial placement is scored directly.

For the drag construction, call the chosen icons "selected". Movers are: a = selected black icon on a black tile, b = selected white on a white tile, c = unselected black on a white tile, d = unselected white on a black tile. Types a and d need white-tile slots (set X); b and c need black-tile slots (set Y). The imbalance |X| − |Y| equals the net number of empty slots that must change tile colour, so excess movers on the heavier side are dragged directly into empty slots of the colour they need (one always exists, by the same counting). The remaining movers satisfy |X| = |Y| and are arranged in a single alternating cycle where each icon's target is the next icon's slot — always the right colour, since X-icons sit on black tiles and Y-icons on white tiles. Rotating the cycle through an empty slot costs L + 1 drags, and the total is at most #movers + 1 ≤ N + 1 ≤ R × C ≤ 6400.

## Verification

All judge samples reproduced (Sample 2's single drag and Sample 3's optimum of 30; the filed Sample 3 sequence uses 4 drags where the page's figure uses 3 — any valid sequence is accepted). 400 random instances were checked end-to-end: the claimed S equals the brute-force optimum for the chosen formulation, and simulating the emitted drags (each from an occupied slot to an empty one) reaches exactly S.
