# 20413 — Up and Down Sequences

Source: https://judge.hkoi.org/task/20413 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Sequences of data values are tested for "runs up" and "runs down". A run is a sequence of numbers that is increasing (non-decreasing) or decreasing (non-increasing). A sequence of numbers may be subdivided into Up and Down runs: for example 1, 2, 3, 2, 1 has a single Up run (1, 2, 3) and a single Down run (3, 2, 1), and in 1, 2, 3, 2, 3, 4, 5 the first three numbers are a run up, the next two a run down, and the last four a run up.

An Up sequence is initiated when a data value exceeds the preceding data value, and a Down sequence is initiated when a data value is less than the preceding data value. An Up sequence terminates when a data value is less than the preceding value; a Down sequence terminates when a data value exceeds the preceding value. After a sequence has terminated, the next sequence is initiated at the point of termination, so the first value of a sequence after the initial one is the last value of the preceding sequence. An Up or Down sequence that terminates with a value equal to the preceding value is not a new sequence — it is a continuation of the preceding sequence — and sequences initiated with an equal value are not considered Up or Down sequences.

For each series, report the average length of its Up sequences and of its Down sequences.

## Input

Input will consist of series of numbers, each series ending with a 0. Each series consists of at least one number. The input is terminated by a 0 (an empty series).

## Output

For each series, output a line in the format:

Nr values = N:  UUUUUU DDDDDD

where N is the number of values in the series, UUUUUU is the average length of the Up sequences and DDDDDD the average length of the Down sequences, each printed with 6 digits after the decimal point. If there are no Up sequences, the average length is 0.000000; similarly for Down sequences.

## Samples

Sample 1 input:
```
1 2 3 0
3 2 1 0
1 2 3 2 1 0
2 2 2 2 3 0
4 4 4 4 3 0
4 4 4 3 3 3 3 0
4 4 4 3 3 3 4 0
5 5 5 5 0
1 2 3 2 3 4 5 0
0
```
Sample 1 output:
```
Nr values = 3:  2.000000 0.000000
Nr values = 3:  0.000000 2.000000
Nr values = 5:  2.000000 2.000000
Nr values = 5:  4.000000 0.000000
Nr values = 5:  0.000000 4.000000
Nr values = 7:  0.000000 6.000000
Nr values = 7:  1.000000 5.000000
Nr values = 4:  0.000000 0.000000
Nr values = 7:  2.500000 1.000000
```

## Notes

The samples fix the length convention, which the statement text describes confusingly: a run's length is the number of transitions (steps) it spans, not the number of values in it — the single Up run in 1 2 3 has length 2, not 3. Equal steps extend the run in progress; equal steps before any run has started attach to the first run that is initiated (2 2 2 2 3 is one Up run of length 4), and a series of equals only (5 5 5 5) has no runs at all. A strict step in the opposite direction closes the current run and itself starts the next run with length 1. The archived program implements exactly these rules and reproduces all nine sample series. Footer on the page: "Copyright UVa Online Judge organizer. Task used under fair use as a license was not specified."

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
