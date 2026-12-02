# T254 Robo's Recursive Realm

Source: HKOI judge, Team Formation Test (judge.hkoi.org/task/T254). C++20 function task; template/grader zip `robo.zip`. One statement variant on all page loads (2026-11-30).

## Problem

Implement `void construct_instructions(int R, int N)`, building one Robo program with `append_F/L/R/J/BB/BW/DIE` and `append_label`. The same program runs on every test case with the given R and N. Robo starts at (1,1) facing down on an N×N grid (5 ≤ N ≤ 100), all border cells walls except one exit, denoted by its closest cell; the exit cell used by the grader is one step outside the border. One box sits in the interior (2 ≤ r,c ≤ N−1); Robo knows neither position. F moves forward (pushing the box if it is directly ahead; a push that would move the box off-grid anywhere except out of the exit is a no-op, as is walking into a wall). BB branches iff the box is immediately ahead; BW branches iff a wall is immediately ahead — the exit cell does **not** count as a wall, and Robo may step onto it. The program must push the box onto the exit cell, or execute DIE iff that is impossible. Limits: ≤ 10⁶ appended instructions, ≤ 10⁵ branches/jumps, ≤ 2×10⁶ executed steps per case. Scoring per subtask is a decreasing function of the program size K (R=0: 100% at K ≤ 60; R=1: 100% at K ≤ 100).

R=1 (recurbox) adds a blackhole, also denoted by its closest edge cell. If Robo pushes the box in the direction from the blackhole toward the grid interior (e.g. rightward for a blackhole on the left edge), the push is replaced by a teleport: the box stays put and Robo reappears on the blackhole's closest cell.

Subtasks: 1 (8) R=0, N=5, box on row 2, exit on top edge; 2 (15) R=0, box row 2, exit top edge; 3 (37) R=0 general; 4 (14) R=1, box row 2, exit top edge, always possible; 5 (10) R=1, box row 2, exit top edge; 6 (16) R=1 general.

## Answer — what the filed program does, and its exact coverage

The filed program (142 instructions, uniform in R and N) solves the **family: box on row 2, exit on the top edge**, which covers subtasks 1–2 outright. It is a counting-free finite-state sweep — Robo's memory is only its position and the program counter, so the exit column is never stored as a number; it is re-located by BW tests whenever needed:

1. **Find the exit column.** Walk along row 1 facing up, BW-testing each cell; the exit column is the unique one where BW fails (the cell ahead is the exit, not a wall).
2. **Aligned case.** If the box is directly below the exit (BB test from (1,cE) facing down), walk around it to (3,cE) and go to the final push.
3. **Find the box.** Walk left along row 2 (BB before every F: bumping into the box from its right side already settles the geometry — the box is left of the exit column, push-right mode), otherwise continue from (2,1) sweeping right with BB tests.
4. **Equality test.** Detour above the box and BW-test its column; if the exit is there, walk around below and finish.
5. **Direction test.** Walk left along row 1 from the box's column, BW-testing: finding the exit means the box must slide left; reaching (1,1) means it must slide right.
6. **Sliding loops.** Push the box one cell at a time along row 2; after *every* push, detour above the box and BW-test its new column. This per-push test is what makes counting unnecessary, and it also guarantees the box never overshoots the exit column.
7. **Final push.** From (3,k) facing up with the box at (2,k) and the exit at (0,k): push once, then BB-test. Success puts the box at (1,k), and one more F pushes it out.

**R=1 behaviour.** The only upward box pushes are the final two, and the only horizontal pushes are the slides. The BB test in step 7 doubles as a teleport detector: if the first final push teleported Robo (recur direction UP), the box is not ahead, and the program executes DIE — which is genuinely correct there, since with a top exit and recur direction UP the box can never move up at all. Consequently the program also handles these R=1 family cases: recur direction DOWN (always; no downward push is ever used), recur direction UP (always reports DIE, correctly), and recur LEFT/RIGHT when the required slide direction is not the recur direction. It does **not** handle R=1 cases where the box must slide in the recur direction (a push would teleport Robo mid-slide and desynchronise the state machine), nor general R=1 play that exploits the teleport deliberately — so subtasks 4–6 are covered only partially, through the cases above.

**Not covered (stated plainly).** Anything outside the family: box not on row 2, or exit not on the top edge (subtasks 3 and 6, and the out-of-family cases of 4–5). On such inputs the exit sweep in step 1 never finds a non-wall cell and the program loops on row 1 until the step limit — it scores 0 there, by design of this partial solution; no claim is made for those subtasks.

## Verification

Built against the zip's `sample_grader.cpp` (the grader's own semantics: exit/blackhole shifted one cell outside the border, teleport on recur-direction pushes, DIE reported verbatim).

- Zip samples: sample 1 (R=0) — both cases "Accepted: Box is at exit"; sample 2 (R=1) — two cases accepted and the third "Reported DIE", exactly as the printed expected output requires.
- R=0 family, exhaustive through the sample grader: every (cB, cE) with box (2,cB), exit (1,cE), for N = 5..9 — 185 cases, all accepted; plus 240 random cases at N ∈ {10, 25, 50, 100}, all accepted.
- R=1 family through the sample grader (N ∈ {5, 6, 8}, all (cB, cE)): recur DOWN (blackhole (1,3)) — 87 cases, all accepted; recur UP (blackhole (N,2)) — 87 cases, all reported DIE; recur LEFT (blackhole (3,N)) restricted to cB ≤ cE — 50 cases, all accepted; recur RIGHT (blackhole (3,1)) restricted to cB ≥ cE — 50 cases, all accepted.

Program size K = 142 instructions (≈ 34 branches/jumps), far inside the append limits; executed steps per case are O(N). By the statement's scoring formula this is ≈ 90% of subtask 1–2 value for R=0 (100% would need K ≤ 60) and ≈ 97% for the covered R=1 cases.

CC BY-SA: problem statement and samples are from the HKOI judge (CC BY-SA 4.0); this write-up and solution are archived under the same terms.
