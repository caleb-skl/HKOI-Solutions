# I1511 — Boxes with Souvenirs

Source: https://judge.hkoi.org/task/I1511 · Time limit: 2.000 s · Memory limit: 512 MB

## Problem

The venue is a circle divided into L identical sections, numbered 0 … L−1 around the circle. There are N teams, each sitting in one section (a section may hold several teams, or none). Initially Aman and all the souvenirs are in section 0. Aman must give one souvenir to each team and then return to section 0. He can carry at most K souvenirs at a time; he picks up souvenirs only in section 0 (instantly), and delivers a souvenir instantly whenever he reaches a section with a team that has not received one yet. Moving to an adjacent section (either direction) takes exactly one second, regardless of how many souvenirs he carries. Find the smallest number of seconds needed.

## Input

The first line contains N, K and L. The second line contains N integers — the section number of each team — in non-decreasing order. (1 ≤ L ≤ 10^9.)

## Output

A single integer: the smallest number of seconds in which Aman can complete his task.

## Samples

Sample input:
```
3 2 8
1 2 5
```
Sample output:
```
10
```
(First trip: carry two souvenirs clockwise, deliver in section 2 and then in section 5, and return to section 0 the other way — 8 seconds for the full loop. Second trip: deliver to section 1 and return — 2 seconds.)

## Constraints

Subtasks (from the first reading of the page): (1) 12 pts, N ≤ 10, K ≤ 10, all sections equally spaced in the original function version's terms; (2) 22 pts, N ≤ 2,000, K ≤ 10^9; (3) 16 pts, N ≤ 2,000; (4) 15 pts, N ≤ 100,000, K ≤ 10^9; (5) 18 pts, N ≤ 100,000, N ≤ K; (6) 17 pts, N ≤ 10,000,000, K ≤ N. The binding global constraint shown on the page is 1 ≤ L ≤ 10^9.

## Notes

A trip serving a set S of teams costs min(L, 2(L − g)), where g is the largest gap between consecutive points of S ∪ {0} on the circle: either loop the whole circle once, or leave the largest gap untraversed and walk the rest of the circle out and back. The archived program splits the teams by their nearer side (clockwise distance p, counterclockwise distance L − p), sorts each side by distance descending, and runs a DP over how many of the farthest teams on each side have been served; a trip takes s teams from one side and t from the other (s + t ≤ K) and costs min(L, 2(a + b)) for the farthest distances a, b it reaches. It reproduces the sample and was verified against brute-force subset DP on hundreds of random small instances. The page's footer: "Copyright IOI 2015 organizer. Licensed under the Creative Commons Attribution 3.0 Unported licence. The task statement may have been modified."

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Copyright IOI 2015 organizer. Licensed under the Creative Commons Attribution 3.0 Unported licence (as stated on the judge).
