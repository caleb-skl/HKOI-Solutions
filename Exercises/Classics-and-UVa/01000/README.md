# 01000 — Append Insert Replace

Source: https://judge.hkoi.org/task/01000 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Given a string and a set of commands, carry out the commands on the string. The string consists of letters (A–Z, a–z), spaces and punctuation (.,;:?!'"-). There are four commands:

- **Append** `<string>`: appends `<string>` to the end of the string.
- **Insert** `<integer> <string>`: inserts `<string>` into the string at position `<integer>` (the first character has position 1); if the position is larger than the length of the string, the string is appended at the end.
- **Cut** `<string>`: cuts the first occurrence of `<string>` from the string.
- **Replace** `<string1> <string2>`: replaces the first occurrence of `<string1>` by `<string2>`; if there is no occurrence, do nothing.

All strings are enclosed in double quotes in the input. As the sample shows, each command line begins with the string to which that command is applied (the commands are independent of each other).

## Input

The first line contains an integer n, the number of commands. Each of the following n lines contains a starting string in double quotes, followed by one command.

## Output

For each command, print `Command #i:` followed by the resulting string in double quotes, where i is the command number starting from 1.

## Samples

Sample 1 input:
```
5
"Music is my very forte" Cut "very "
"Oh when the saints go marching" Append " in"
"I to be in the number" Insert 3 "want "
"See spot run" Replace "spot" "Spot"
"Run Spot run" Cut "doesn't exist"
```
Sample 1 output:
```
Command #1: "Music is my forte"
Command #2: "Oh when the saints go marching in"
Command #3: "I want to be in the number"
Command #4: "See Spot run"
Command #5: "Run Spot run"
```

## Constraints

The length of the original string plus the length of the string in the command is at most 200.

## Notes

The page's Input section says the second line contains the original string and the commands follow, but the sample shows each command line carrying its own starting string — the archived program follows the sample. Cut of a string that does not occur leaves the string unchanged (sample command 5), as with Replace. Insert at position p places the new string immediately before the character currently at position p.

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
