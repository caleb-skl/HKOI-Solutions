# I0322 - Amazing Robots

Source: HKOI Judge — IOI 2003 "Amazing Robots" (External Competitions / IOI). Time limit 3.000 s; memory limit 64 MB.

## Problem

Two robots sit in two separate mazes (each at most 20×20, `#` walls, `.` open, `X` the robot's start). The same command (N, S, E or W) is broadcast to both each minute; a robot moves one square unless a wall blocks it, and leaves its maze by stepping outside it, after which it ignores commands. Each maze has up to 10 guards patrolling straight segments of 2–4 squares: a guard steps one square per minute, simultaneously with the robots, reversing at the segment ends. A robot is captured if it ends a minute on a guard's square or swaps squares with a guard during a minute. Find a shortest command sequence (at most 10,000 commands) after which both robots have exited uncaptured, or output -1 if none exists.

## Sample

For the page's sample (a 5×4 maze with one guard patrolling between (4, 3) and (4, 2), and a guard-free 4×4 maze), the optimum is 8 commands; the page's sequence E N E S S S E S works.

## Answer

See `solution.py`: a guard on a segment of length L has period 2(L−1) ∈ {2, 4, 6}, so the joint guard configuration repeats every 12 minutes, and BFS over (robot 1's cell or exited, robot 2's cell or exited, t mod 12) with the capture rules checked on every minute transition finds a shortest sequence. Verified on the sample (the published sequence validates under an independent simulator; the solver also finds a valid 8-command sequence), on an open-field case, and on a boxed-in robot (−1).

---
Statement summary based on the HKOI Judge task page. Copyright IOI organizer. Task used under fair use as a license was not specified.
