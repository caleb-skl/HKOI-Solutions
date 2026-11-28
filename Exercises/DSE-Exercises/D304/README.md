# D304 — Hangman

Source: https://judge.hkoi.org/task/D304 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Hangman is a word guessing game. There is a secret word of lower case English letters; initially all letters are hidden as "_". The player guesses letters one by one; after each guess, all occurrences of the guessed letter are revealed. After each guess, output the current state of the secret word, with letters not yet guessed as "_" and the characters separated by a single space. The game ends when all letters are guessed.

## Input

Line 1: the secret word. The following lines are the guesses, one lower case letter per line.

## Output

After each guess, one line: the current state of the secret word, characters separated by a single space.

## Constraints

- The length of the secret word is between 1 and 20 inclusive
- The number of guesses is between 1 and 26 inclusive

## Samples

### Sample 1

Input:
```
subscrg
a
e
u
s
g
b
c
```

Output:
```
_ _ _ _ _ _ _
_ _ _ _ _ _ _
_ u _ _ _ _ _
s u _ s _ _ _
s u _ s _ _ g
s u b s _ _ g
s u b s c _ g
```

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
