# 20111 — History Grading

Source: https://judge.hkoi.org/task/20111 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Many problems in life involve determining the order of various events, for instance, in history. In this problem, we are concerned with the relative order of n historical events. In a history examination, a student is asked to rank the n events in chronological order; that is, the first event is the earliest, the second is the next earliest, and so on. The student's score is determined by how well his ranking agrees with the correct ranking. The score is the maximum number of events that are ranked in the correct relative order in both rankings; that is, the longest sequence of events that appears as a subsequence in both rankings. The score ranges from 1 to n. For example, suppose the correct order of events is 1 2 3 4 and the student gives 2 4 3 1. Then the student's score is 2, since the sequences 2 3 and 2 4 are both in the correct relative order in both rankings.

## Input

The first line of the input consists of a single number n, the number of historical events. The second line consists of n numbers: the correct order. The last line of the input consists of n numbers: the student's ranking. For each student ranking, output a line with the score of that ranking. (Further student rankings, and further test cases beginning with a new n, may follow until the end of input.)

## Output

For each student ranking, output a line with the score of that ranking.

## Samples

Sample 1 input:
```
4
4 2 3 1
1 3 2 4
```
Sample 1 output:
```
1
```

Sample 2 input:
```
4
4 2 3 1
2 3 4 1
```
Sample 2 output:
```
3
```

## Constraints

1 ≤ n ≤ 20.

## Notes

This is the classic ACM problem "History Grading" (UVa 111). Its long-standing convention — which the wording on this page only hints at — is that each ranking line lists, for events 1…n in event-number order, the chronological rank of that event: the i-th number is the rank of event i, not the event at position i. The archived program converts each ranking to the chronological sequence of events it describes and scores the student by the longest common subsequence of the two sequences. (Both samples agree with this reading; they also happen to agree with the naive sequence reading, which is not true in general.) The input may contain several student rankings for one correct order, and several test cases; a line with a single number starts a new test case. Footer on the page: "Copyright ACM. Task used under fair use as a license was not specified."

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
