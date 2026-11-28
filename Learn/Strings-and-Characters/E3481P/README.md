# E3481P — Reveal State after One Guess (Python)

Source: https://judge.hkoi.org/task/E3481P · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

In a word guessing game the secret word is hidden by underscores ('_'). When a player guesses a letter, every occurrence of that letter in the secret word is revealed at its matching position; all other positions remain underscores. Complete the marked part of the supplied Python program to reveal the guessed letter at every matching position.

## Input

Line 1: the secret word S. Line 2: the guessed lowercase letter G.

## Output

One line: at each position, G when the character of S is G, otherwise '_'. No spaces.

## Constraints

- 1 ≤ |S| ≤ 20
- S and G are lowercase English letters

## Samples

### Sample 1

Input:
```
banana
a
```

Output:
```
_a_a_a
```

### Sample 2

Input:
```
code
x
```

Output:
```
____
```

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
