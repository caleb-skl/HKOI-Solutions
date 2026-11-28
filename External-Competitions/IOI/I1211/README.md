# I1211 - Pebbling Odometer

Source: HKOI Judge — IOI 2012 "Odometer" (External Competitions / IOI)

## Problem

This is an output-only task: the submission is a zip of Davinci programs, one per subtask (subtask1.txt ... subtask5.txt; maximum zip size printed as "24 bytes (16MB)", evidently 2^24 bytes). Davinci stands on a 256 x 256 grid of cells, each holding 0 to 15 pebbles. He starts at (0, 0) facing north. His programs use the commands:

- `left`, `right`: turn 90 degrees
- `move`: move one cell forward (moving off the grid has no effect — the page's first example program starts with a northward `move` at (0, 0) marked "no effect", and ends at (0, 2) after `right, move, move`)
- `get`: take a pebble from the current cell, if there is one
- `put`: place a pebble on the current cell, if there are fewer than 15
- `halt`: stop
- labels `name:`, and jumps `jump L` (always), `border L` (if the current cell is on the border), `pebble L` (if the current cell holds a pebble)
- `#` starts a comment

A program's size is its number of commands; its execution length is the number of commands executed.

Note: the judge also serves a corrupted version of this page (with commands that do not exist in the language and different subtask details). The version archived here is the consistent one, which is the original IOI 2012 task.

## Subtasks

1. (9 points) x pebbles at (0, 0) and y pebbles at (0, 1), all other cells empty. End at (0, 0) if x <= y, else at (0, 1). Program size at most 100, execution at most 1,000.
2. (12 points) Same setup, but the final pebble counts must be exactly restored; the ending position is free. Size at most 200, execution at most 2,000.
3. (19 points) Exactly two pebbles, at (0, x) and (0, y) with x != y and x + y even. End at the midpoint cell (0, (x+y)/2). Size at most 100, execution at most 200,000.
4. (up to 32 points) At most 15 pebbles in total, no two in the same cell. Collect all of them into (0, 0). Size at most 200; the score depends on the execution length (full marks at 200,000 or less, zero at 2,000,000).
5. (up to 28 points) Any pebble counts. The counts must be unchanged at the end, and Davinci must end at a cell holding the minimum number of pebbles. The score depends on the program size (full marks at 444 or less, zero at 4,440); execution at most 44,400,000.

## Answer

`subtask1.txt`, `subtask2.txt` and `subtask3.txt` are verified Davinci programs for subtasks 1-3:

- Subtask 1 (14 commands, worst execution 168): repeatedly take one pebble from each cell in turn; stop in (0, 0) when it runs out first (x <= y) or in (0, 1) when it has a pebble left over (x > y).
- Subtask 2 (46 commands, worst execution 475): consume pairs as in subtask 1 while counting the pairs in cell (1, 1), then restore one pebble to each of (0, 0) and (0, 1) per counted pair; no other cell is left disturbed.
- Subtask 3 (25 commands): walk the two pebbles toward each other one step at a time — pick up the left pebble, step east, set it down, walk to the right pebble, pick it up, step west; if the destination cell already holds the other pebble they have met at the midpoint, otherwise set it down and repeat. The parity condition guarantees an exact meeting.

`solution.py` contains a simulator for the language and a verifier that runs the three programs on every allowed input (all 256 count pairs for subtasks 1-2, all positions up to column 60 for subtask 3) — all pass. Subtasks 4 and 5 are open-ended optimisation subtasks and no programs are archived for them.

---
Statement summary based on the HKOI Judge task page. Copyright IOI 2012 organizer. Licensed under the Creative Commons Attribution 3.0 Unported licence. The task statement may have been modified.
