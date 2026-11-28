# I1321 - Cave

Source: HKOI Judge — IOI 2013 "Cave" (External Competitions / IOI)

## Problem

This is a grader (function) task. There are N switches and N doors in a cave, each switch connected to one door (a permutation). Each switch has an unknown correct position (0 or 1); a door is open exactly when its switch is in the correct position. You may make at most 70,000 calls to tryCombination(S): you propose a position for every switch, and it returns the number of the first closed door, or -1 if all doors are open. Determine the correct position of every switch and which door each switch controls, and report them with answer(S, D), where S is the correct combination and D[i] is the door connected to switch i.

Entry point: `exploreCave(N)`, calling the grader's tryCombination(S) and answer(S, D).

## Sample interaction

With N = 4, correct combination S = [1, 1, 1, 0] and D = [3, 1, 0, 2]:

- tryCombination([1, 0, 1, 1]) returns 1 (switch 1 is wrong, so door 1 is the first closed door)
- tryCombination([0, 1, 1, 0]) returns 3
- tryCombination([1, 1, 1, 0]) returns -1

## Constraints

N up to 5,000; at most 70,000 calls to tryCombination.

## Note on the statement

The judge also serves an incompatible variant of this page in which tryCombination returns the NUMBER of open doors and a door is open when its switch is "up". That variant's own sample (answer S = [1, 0, 1, 1], D = [3, 1, 0, 2]) contradicts it: under its semantics that combination would leave the door of the switch set to 0 closed. The version above is the consistent one (it is the original IOI 2013 task) and is the one implemented here.

## Answer

See `solution.py`: `exploreCave(N, tryCombination, answer)`. Doors are fixed in order 0, 1, ..., N-1: with all earlier switches at their correct positions, one probe with all unknown switches at 0 reveals door d's correct position, and binary search over the unknown switches (flipping one half at a time and watching whether door d closes) identifies its switch. This uses about N log N calls — 56,822 for the worst pattern tested at N = 5,000, within the 70,000 limit — and was verified against a simulated grader on random configurations.

---
Statement summary based on the HKOI Judge task page. Copyright IOI 2013 organizer. Licensed under the Creative Commons Attribution 3.0 Unported licence. The task statement may have been modified.
