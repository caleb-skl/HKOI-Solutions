# T182 Cave Exploration

Source: HKOI judge, Team Formation Test (judge.hkoi.org/task/T182). Interactive function task: implement `explore(maxN, L, F, D)` in C/C++ or Pascal only. (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

A cave of N rooms (2 ≤ N ≤ maxN ≤ 100) joined by N−1 corridors forms a tree, but N and the structure are unknown. A robot starts in one room, its left arm pointing at one corridor. It supports five operations: `chooseCorridor(x)` (walk clockwise past corridors and enter one), `placeFlag()` / `removeFlag()` (it carries F identical flags, initially none placed), `countFlags()` (flags in the current room), and — only when D is true — `detectDeadEnd()` (whether the current room has exactly one corridor). Each operation may be called at most L times. The robot must then call `reportRooms(N)` once and `reportCorridor(u, v)` exactly N−1 times; the reported tree must be isomorphic to the real one.

The judge page rotates between two variants. The live-last one (archived here) has 7 subtasks — maxN = 20 then 100, L = 60000 (30000 in subtask 7), F = 10000 / 10000 / 10000 / 1000 / 100 / 2 / 2, D = true except in subtask 7 — and the subtasks are gated: failing subtask i blocks the points of all later subtasks. An earlier-seen variant has 9 subtasks with different parameters and an extra note that the starting room is not considered a dead end; the operations and reporting rules are the same in both.

## Grader semantics differ from the printed statement

The statement's worked example says that if the arm points at corridor A (with corridors A–E clockwise), `chooseCorridor(1)` enters A, `chooseCorridor(2)` enters B, and so on — i.e. the entered corridor is (pointed + x − 1) mod deg. The sample grader does not implement this. Probing the official sample grader (tree 1–2, 1–3, 1–4, 4–5; start room 1, arm initially pointing at the corridor to room 4) shows instead:

- `chooseCorridor(1)` from the start room enters a leaf corridor (to room 2 or 3), not the corridor to room 4 that the arm points at.
- An 8-step walk of repeated `chooseCorridor(2)` calls has detectDeadEnd pattern F T F T F F F T F (after the start), matching the rule below step for step; the printed rule predicts a different pattern (steps 6–7 swapped).

The rule the grader implements is: **if the arm points at the corridor with cyclic index ρ in the current room, `chooseCorridor(x)` enters the corridor with index (ρ + x) mod deg** — the pointed corridor itself is entered only when x ≡ 0 (mod deg). (On arrival in a room, the arm points at the corridor just traversed, whose index is ρ for the next call.) The solution is written against the grader's rule, following the same archive policy as T194 and T234, where the grader/sample behaviour also overrode the printed text.

## Answer

Under the grader's rule, `chooseCorridor(1)` always enters the corridor immediately clockwise after the one just traversed. Calling it repeatedly therefore performs the classic Euler tour of the tree: every corridor is traversed exactly twice, once in each direction, and the walk returns to the start room after 2(N−1) steps.

The exploration needs no degree information and no backtracking primitive:

1. Place a flag in the start room.
2. Repeat `chooseCorridor(1)`. On arriving in a room, call `countFlags()`:
   - If the current room before the step was the start room and the new room already has a flag, the tour is complete — stop.
   - If the new room has a flag, it is the parent of the room just left (in a tree, the only already-visited neighbour) — backtrack in the bookkeeping stack.
   - If it has no flag, it is a first visit: record the edge from the previous room, place a flag in it, and descend.
3. Report the recorded rooms and edges.

The walk takes 2(N−1)+1 ≤ 199 `chooseCorridor` calls and the same order of `countFlags` calls, far below L. One flag per room is needed in the worst case, so this covers subtasks 1–5 (F ≥ 100 ≥ N), an estimated 63/100 under the live-last subtask table. **Subtasks 6–7 (F = 2) are not covered**: with only two flags, visited rooms cannot all be marked, arrivals can no longer be classified as child vs. parent, and the walk misclassifies rooms (verified against the sample grader: the 5-room sample with F = 2 runs away until the call limit). A two-flag protocol would need a fundamentally different identification method (e.g. repeated tours identifying one room per tour); it is left open and documented here rather than faked.

Validation: the official sample grader reports `Correct` on the printed sample, and on 376 randomised tests (random trees with N up to 100, random start room and initial corridor, F = 10000 and F = 100, including paths and stars at N = 100) — 0 failures. Nothing was submitted to the judge; solutions are written and tested locally only.
