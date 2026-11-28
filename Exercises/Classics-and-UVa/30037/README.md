# 30037 — Bridge UVA

Source: https://judge.hkoi.org/task/30037 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

The puzzle is called "Bridge and Torch". There are n persons on one side of a river, and they need to cross the river by walking on a bridge. It is dark so they need a torch to cross the bridge. At most 2 persons can cross the bridge at a time, and when two people cross, they cross at the speed of the slower person. Each person has a crossing speed (times may coincide). When a person crosses the bridge, he/she must carry the torch. The torch cannot be thrown across the bridge. Find the minimal time for all persons to cross the bridge, and a strategy achieving it.

## Input

The input is a sequence of cases. Each case starts with a line containing a positive integer n ≤ 1000, the number of persons. The next n lines are the times it takes each person to cross the bridge; each crossing time is an integer between 1 and 100. At the end of the input there will be a line with a single 0.

## Output

For each case, output the minimal total time on a line, then the strategy: for each crossing or return trip, one line with the names of the person(s) making that trip. Note that the names of the persons are the crossing times (two persons with the same crossing time have the same name). There should be a blank line between outputs of different cases, and no blank line at the end of the output.

## Samples

Sample 1 input:
```
4
1
2
5
10
0
```
Sample 1 output:
```
17
1 2
1
5 10
2
1 2
```

## Notes

This is UVa 10037. The archived program uses the classic optimal strategy: sort the times; while more than three people remain on the starting side, ferry the two slowest across either escorted by the two fastest (fastest pair crosses, fastest returns, the two slowest cross, second fastest returns — cost slowest + fastest + 2·second-fastest) or by the fastest alone (fastest + slowest cross, fastest returns, fastest + second-slowest cross, fastest returns — cost slowest + second-slowest + 2·fastest), whichever is cheaper; finish with the standard endings for 1, 2 or 3 people. The statement contradicts itself about whether crossing times are distinct ("Each person has a different crossing speed" versus "many people may have the same crossing time"); the program allows duplicates, and since names are the times, the trip list is unambiguous to the checker. Footer on the page: "Copyright UVa Online Judge organizer. Task used under fair use as a license was not specified."

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
