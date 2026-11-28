# I1713 — Toy Train

Source: https://judge.hkoi.org/task/I1713 · Time limit: 2.000 s · Memory limit: 1024 MB

## Problem

There are n stations, numbered 0 to n−1, and m directed tracks; each track goes from a station u to a station v (u ≠ v), with no duplicate tracks. Some stations have a charging station: a_i = 1 if station i has one, 0 otherwise. The toy train starts at a station of your choice, fully charged. In each step it follows a track to another station. It becomes fully charged again whenever it is at a station with a charging station. A fully charged train can travel along n tracks; it runs out of energy just when it enters the (n+1)-th track. For each station i, determine whether the train can start at i and keep moving forever, and output r_i = 1 if so, 0 otherwise. As the statement itself notes, this is the case if and only if the train can reach a directed cycle that contains a charging station (any approach walk shortens to a simple path plus a segment of the cycle — at most n − 1 tracks — so the battery always suffices, and on the cycle it recharges every loop).

## Input

The first line contains two integers n and m. The second line contains n integers a_0 … a_{n−1}. Then m lines follow, each containing two integers u_i and v_i, the start and end stations of the i-th track.

## Output

Output one line containing n integers r_0 … r_{n−1} separated by spaces.

## Samples

Sample input (as printed on the page — see the note below):
```
2 4
0 1
1 0
0 0
0 1
1 0
1 1
```
Sample output:
```
1 1
```

## Constraints

1 ≤ n ≤ 1000000; 0 ≤ m ≤ 1000000; 0 ≤ u_i, v_i ≤ n−1; u_i ≠ v_i; a_i ∈ {0, 1}. Subtasks: (1) 9 pts, v_i = u_i or v_i = u_i + 1 for all i; (2) 10 pts, n ≤ 1000, m ≤ 10000; (3) 11 pts, a_i = 1 for all i; (4) 15 pts, m ≤ 100000; (5) 20 pts, n ≤ 100000; (6) 35 pts, no additional constraints.

## Notes

Two page inconsistencies: the sample input as printed contains the tracks (0, 0) and (1, 1), which violate the stated constraint u_i ≠ v_i — with n = 2 there are only two legal tracks, (0, 1) and (1, 0), and the output 1 1 is correct for the graph containing them; and subtask 1 allows v_i = u_i, contradicting the same constraint. The archived program computes the strongly connected components (iterative Kosaraju), marks the cyclic components that contain a charging station, and answers 1 for every station that can reach one. The page's footer: "Copyright IOI 2017 organizer. Licensed under the Creative Commons Attribution 3.0 Unported licence. The task statement may have been modified."

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Copyright IOI 2017 organizer. Licensed under the Creative Commons Attribution 3.0 Unported licence (as stated on the judge).
