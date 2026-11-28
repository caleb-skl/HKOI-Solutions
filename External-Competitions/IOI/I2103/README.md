# I2103 — Robot

Source: https://judge.hkoi.org/task/I2103 · Time limit: 2.000 s · Memory limit: 1024 MB · Languages on the judge: C++17 only

## Problem

There is an n × m grid. A cell is either empty (0) or a wall (1). A robot starts at (0, 0). It moves in the four directions up, down, left, right. Write a program which controls the robot, and returns to the top-left corner (0, 0) as soon as possible. In each step, if the robot tries to move to a neighbouring cell in some direction, then: if the cell is outside the grid or is a wall, the robot remains at its current cell; otherwise the robot moves to the cell. The robot only knows the dimensions n and m, but not the locations of the walls. Design a heuristic that performs well: in the tests the grids are randomly generated, so the task cannot be solved efficiently; the goal is to move the robot as little as possible.

## Implementation

Implement one function: `void find(int n, int m, int grid[][])`, where grid[i][j] is 1 if cell (i, j) is a wall and 0 if it is empty. Inside the function you may call the grader functions `bool up()`, `bool down()`, `bool left()`, `bool right()`; each moves the robot one step in that direction if possible and returns true, and returns false (robot stays) otherwise. When the function finishes, the robot should be at (0, 0). The grader counts the total number of calls as the number of steps.

## Samples

Sample grader input:
```
2 2 700
1 0
0 1
```
Sample grader output:
```
2 UL
```

## Constraints

For all test cases, q = 700.

## Notes

The archived program performs a depth-first exploration driven purely by the return values of the movement calls: it visits every reachable empty cell and backtracks to (0, 0), which is the natural complete-exploration reading of the task. Two quirks of the page are worth recording: the parameter q (= 700) is never defined in the statement text — it appears only in the sample input and the line "For all test cases, q = 700"; and although the signature hands the function a grid array, the statement simultaneously says the robot does not know the wall locations, so the archived program ignores the array's contents and learns the maze from the movement results (in the sample the array even marks the start cell (0, 0) as a wall). The page's footer: "Copyright IOI 2021 organizer. Licensed under the Creative Commons Attribution 3.0 Unported licence. The task statement may have been modified."

## Answer

See [`solution.py`](./solution.py) in this folder. It defines `find(n, m, grid, up, down, left, right)` with the four movement functions passed in as callables, so it can be driven by a simulated grader; on the judge they would be bound to the grader's functions.

---
Copyright IOI 2021 organizer. Licensed under the Creative Commons Attribution 3.0 Unported licence (as stated on the judge).
