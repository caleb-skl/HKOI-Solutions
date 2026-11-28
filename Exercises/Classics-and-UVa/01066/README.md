# 01066 — Mastermind

Source: https://judge.hkoi.org/task/01066 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Mastermind is a game for two players. One of the players creates a secret code which consists of four beads of different colours. The other player tries to guess the code. The colours available are R (red), O (orange), Y (yellow), G (green), B (blue) and P (purple). The code is represented by a string of length 4 consisting of the letters 'R', 'O', 'Y', 'G', 'B' and 'P' with no letter repeated. For each guess, the number of colours which are in the right position and the number of colours which are in the wrong position are reported. For example, if the secret code is GROY and the guess is BGYP, then there are 0 colours in the right position and 2 colours in the wrong position. Write a program to determine the secret code given the guesses made so far.

## Input

The first line of the input contains the number n (1 ≤ n ≤ 6), which is the number of guesses made so far. Then followed by n lines, each line contains a 4-character string followed by two spaces. The next number is the number of colours which are in the right position, followed by another number which is the number of colours which are in the wrong position.

## Output

If the secret code can be uniquely determined, write the secret code to the standard output. If there is no possible code, output "No solution". If there is more than one possible code, output "Not yet defined".

## Samples

Sample 1 input:
```
5
BGYP  0  2
GBRO  1  2
ORBP  1  1
ROYG  0  4
YRGO  1  3
```
Sample 1 output:
```
GROY
```

Sample 2 input:
```
2
BGYP  0  2
BGYP  1  1
```
Sample 2 output:
```
No solution
```

Sample 3 input:
```
1
BGYP  0  2
```
Sample 3 output:
```
Not yet defined
```

## Constraints

1 ≤ n ≤ 6.

## Notes

There are only 6·5·4·3 = 360 possible codes; the archived program tests every one of them against all the guesses. The "wrong position" count is the number of guessed colours that appear in the code but in a different position.

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
