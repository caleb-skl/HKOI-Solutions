# 30107 — What is the Median?

Source: https://judge.hkoi.org/task/30107 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Median is the statistical centre of a data set. Suppose you have a set of numbers a1, …, an. First sort them in increasing order: a[1] ≤ a[2] ≤ … ≤ a[n]. The median is a[(n+1)/2] (using integer division) if n is odd, and (a[n/2] + a[n/2+1]) / 2 (integer division) if n is even — the middle value for odd n, and the average of the two middle values (rounded down) for even n. When a new number arrives, it is added to the data set and the median changes. Write a program to compute the median of the data set after each new number arrives.

## Input

The numbers arrive one per line until the end of input (see the note below).

## Output

For each number in the input, output the median of all numbers seen so far, on a separate line.

## Samples

Sample 1 input:
```
1
3
4
60
70
50
2
```
Sample 1 output:
```
1
2
3
3
4
27
4
```

## Notes

The page's Input section describes a different framing (data sets headed by a count N, terminated by N = 0), but that reading cannot produce the sample: parsed that way the input would be the sets {3} and {60, 70, 50, 2}. The sample is exactly the running median of the single stream 1, 3, 4, 60, 70, 50, 2 (after the sixth number the sorted set is 1, 3, 4, 50, 60, 70 and the median is (4 + 50) / 2 = 27), so the archived program implements the stream reading: every integer in the input is a data value, and the median is printed after each. It maintains the two halves in heaps (the smaller half in a max-heap of size ⌈n/2⌉, the rest in a min-heap). Footer on the page: "Copyright UVa Online Judge organizer. Task used under fair use as a license was not specified."

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
