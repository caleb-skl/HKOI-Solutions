# 30557 — XYZZY

Source: https://judge.hkoi.org/task/30557 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

In the game of Colossal Cave Adventure, the rooms form a graph and the problem is to get from the entrance room to the treasure room. A player begins the game in room 1 with 100 energy. Each room has an energy value; when you enter a room, your energy changes by the amount specified for that room. The goal is to enter the room numbered n (the treasure room), where n is the number of rooms. The starting room has energy 0, and cannot be changed. If the energy level is ever negative when visiting a room, the player dies. Determine if the player can reach the treasure room.

## Input

Each test case starts with n, the number of rooms in the dungeon (1 ≤ n ≤ 100). For each room i, a line contains two integers: the energy (between −100 and 100) and the number of doorways of room i; the doorways are given as integers on the same line (if there are any), separated by blanks. The room numbers are from 1 to n.

## Output

For each test case, output "winnable" or "hopeless" on a line by itself.

## Samples

Sample 1 input:
```
5
0 1 2
-60 1 3
-60 1 4
20 1 5
0 0
```
Sample 1 output:
```
hopeless
```

Sample 2 input:
```
5
0 1 2
20 1 3
-60 1 4
-60 1 5
0 0
```
Sample 2 output:
```
hopeless
```

Sample 3 input:
```
5
0 1 2
21 1 3
-60 1 4
-60 1 5
0 0
```
Sample 3 output:
```
winnable
```

Sample 4 input:
```
5
0 1 2
20 2 1 3
-60 1 4
-60 1 5
0 0
```
Sample 4 output:
```
winnable
```

## Notes

This is UVa 10557. The samples fix two points the statement leaves open: energy of exactly 0 on entering a room is fatal (Sample 2 ends the chain at 100 + 20 − 60 − 60 = 0 and is hopeless, while Sample 3, ending at 1, is winnable), and looping to gain energy is allowed (Sample 4 loops between rooms 1 and 2). The archived program relaxes the best achievable energy per room (energies must stay positive), detects rooms on or after a reachable positive cycle, and reports winnable if the treasure room is reachable with positive energy or from such a cycle. The page does not state the input terminator; the program stops at a line containing −1 or at end of input.

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task used under fair use as a license was not specified (as stated on the judge; statement © UVa Online Judge organizer).
