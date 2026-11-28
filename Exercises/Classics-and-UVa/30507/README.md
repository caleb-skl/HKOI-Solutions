# 30507 — Waking up brain

Source: https://judge.hkoi.org/task/30507 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Your brain is composed of many areas, connected to each other as a graph. An area which is not awake will wake up when it is connected to at least three other areas that are awake. Given the connections and the areas that are awake initially, how many years will it take for the whole brain to wake up? If it will never wake up, print "THIS BRAIN NEVER WAKES UP".

## Input

The first line contains an integer N, the number of areas. The second line contains an integer M, the number of connections between the areas. The third line contains three characters, representing the three areas that are awake in the beginning. The next M lines each contain two characters, representing a connection between two areas. Areas are named with capital letters from A to Z.

## Output

If the whole brain wakes up, output "WAKE UP IN, n, YEARS", where n is the number of years it will take. If the whole brain never wakes up, output "THIS BRAIN NEVER WAKES UP".

## Samples

Sample 1 input:
```
6
11
HAB
AB
AC
AH
BD
BC
BF
CD
CF
CH
DF
FH
```
Sample 1 output:
```
WAKE UP IN, 3, YEARS
```

## Notes

This is UVa 10507. One "year" is one simultaneous round: every sleeping area with at least three awake neighbours wakes up at the same time (in the sample, C wakes in year 1 through A, B and H; F in year 2 through B, C and H; D in year 3 through B, C and F). The Input section calls N "the number of slept areas", but in the sample N = 6 is the total number of areas (A, B, C, D, F, H), three of which start awake; the archived program takes the set of areas from the letters that appear in the input. The output line reproduces the page's punctuation exactly, commas and spaces included.

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task used under fair use as a license was not specified (as stated on the judge; statement © UVa Online Judge organizer).
