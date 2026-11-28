# I1621 — Paint By Numbers

Source: https://judge.hkoi.org/task/I1621 · Time limit: 2.000 s · Memory limit: 256 MB

## Problem

There is a strip of n cells. Each cell will be painted black ('X') or white ('_'). You are given a string s of length n describing the current state: s[i] is 'X' if cell i is known to be black, '_' if it is known to be white, and '.' if it is unknown. You are also given the numbers of consecutive black cells in the final painting, in order: there are k blocks of black cells, with lengths c_0 … c_{k−1} (k can be 0, meaning no black cells), separated by at least one white cell. A painting is consistent if it matches s at all known cells and its black blocks are exactly c_0 … c_{k−1} in order. For each cell, determine whether it is black in all consistent paintings, white in all consistent paintings, or black in some and white in others, and output a string t of length n with t[i] = 'X', '_' or '?' accordingly.

## Input

The first line contains the string s. The second line contains the integer k followed by the k integers c_0 … c_{k−1} (the page's statement text describes k and the c values as being on separate lines, but the samples print them on one line; the archived program accepts both).

## Output

Output the string t as defined above.

## Samples

Sample 1 input:
```
..........
2 3 4
```
Sample 1 output:
```
??X???XX??
```
(The consistent paintings are XXX_XXXX__, XXX__XXXX_, XXX___XXXX, _XXX_XXXX_, _XXX__XXXX and __XXX_XXXX; cells 2, 6 and 7 are black in all of them.)

Sample 2 input:
```
........
2 3 4
```
Sample 2 output:
```
XXX_XXXX
```
(The solution is uniquely determined.)

Sample 3 input:
```
..._._....
1 3
```
Sample 3 output:
```
???___????
```
(Cell 4 must be white as well: no three consecutive black cells fit between the white cells at indices 3 and 5.)

Sample 4 input:
```
.X........
1 3
```
Sample 4 output:
```
?XX?______
```
(The only consistent paintings are XXX_______ and _XXX______.)

## Constraints

1 ≤ n ≤ 100000; 0 ≤ k ≤ n; 1 ≤ c_i ≤ n; the sum of the c_i is at most n. Subtasks: (1) 7 pts, s contains only '.'; (2) 3 pts, n ≤ 20; (3) 22 pts, n ≤ 1000; (4) 27 pts, n ≤ 10000; (5) 21 pts, n ≤ 50000; (6) 10 pts, k ≤ 1; (7) 10 pts, no additional constraints.

## Notes

The archived program runs a forward and a backward DP over prefixes (which blocks can be realised in each prefix/suffix), then marks a cell black-possible if it lies inside some feasibly placed block and white-possible if a feasible split passes it as white; it was verified against brute-force enumeration of all consistent paintings on random small puzzles. The page's footer: "Copyright IOI 2016 organizer. Licensed under the Creative Commons Attribution 3.0 Unported licence. The task statement may have been modified."

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Copyright IOI 2016 organizer. Licensed under the Creative Commons Attribution 3.0 Unported licence (as stated on the judge).
