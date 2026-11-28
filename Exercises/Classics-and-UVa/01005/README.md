# 01005 — Napster Cheating

Source: https://judge.hkoi.org/task/01005 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

One way of cheating Napster is to reverse a music file's name: the name before the `.mp3` suffix is reversed and the suffix kept (for example `aXbYc.mp3` becomes `cYbXa.mp3`). Given a list of file names, reverse each of them in this way. If there are any duplicates among the reversed names, print `CHEATING`; otherwise print the reversed names, one per line, in the original order.

## Input

The first line contains an integer, the number of files. Each following line contains a file name.

## Output

If any duplicates arise after reversing, print `CHEATING`. Otherwise print the reversed file names, one per line.

## Samples

Sample 1 input:
```
2
yoT suolevraM ehT - yraM & luaP ,reteP.mp3
)roniM G ni( 04.oN ynohpmyS - trazoM.mp3
```
Sample 1 output:
```
Peter, Paul & Mary - The Marvelous Toy.mp3
Mozart - Symphony No.40 (in G Minor).mp3
```

## Constraints

No constraints are stated on the page.

## Notes

The description says "reverse the file name", but its own example (`aXbYc.mp3` → `cYbXa.mp3`) and both sample names show that only the part before `.mp3` is reversed and the suffix stays at the end; a whole-string reversal would end in `3pm.`. The archived program reverses the stem of `.mp3` names (and, for any name without that suffix, the whole name).

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
