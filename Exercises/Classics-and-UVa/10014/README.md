# 10014 — Print Words in Lines

Source: https://judge.hkoi.org/task/10014 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Word processors often do line breaking. In this problem, you are required to print words in lines so that the total penalty is minimized. In this problem, you are given a sequence of words. You know the length of each word, but not the actual words. The length of each word is a positive integer. The words are to be printed in order in lines. The lines are of the same length M. Each word occupies a number of characters equal to its length, and there is a single space between two consecutive words in the same line. When you print a line, the penalty of the line is the square of the difference between 20 and the actual number of characters in the line, if the line is not full. If the line is full, the penalty is 0. The total penalty is the sum of all the penalties from all lines. Find the minimum total penalty.

For example, you are given the lengths of words in a text of fourteen words: 4, 2, 1, 4, 2, 8, 5, 3, 3, 7, 4, 3, 3, 10. If the length of a line is 20, a possible way to print them is:

Print / a text of / fourteen words / and the longest / word / has ten characters

The first line has 7 characters, so the penalty is (20-7)^2 = 169; the second line has 9 characters, so the penalty is (20-9)^2 = 121; the third line has 14 characters, so the penalty is (20-14)^2 = 36; the fourth line has 15 characters, so the penalty is (20-15)^2 = 25; the fifth line has 4 characters, so the penalty is (20-4)^2 = 256; the sixth line has 18 characters, so the penalty is (20-18)^2 = 4. The total penalty is 169+121+36+25+256+4 = 611. This is not the minimum penalty. The minimum penalty is 33. You may assume that the length of the longest word is no longer than the length of a line.

## Input

The first line of a test case contains two integers M and N. The second line contains N integers, the lengths of the words. You may assume that 1 ≤ N ≤ 1000, 1 ≤ M ≤ 1000, and each word length is a positive integer no longer than M. The input must be read from standard input.

## Output

For each test case, your program should output a single integer on a line, which is the minimum total penalty. The output must be written to standard output.

## Samples

Sample 1 input:
```
20 14
4 2 1 4 2 8 5 3 3 7 4 3 3 10
```
Sample 1 output:
```
33
```

Sample 2 input:
```
30 14
4 2 1 4 2 8 5 3 3 7 4 3 3 10
```
Sample 2 output:
```
146
```

## Constraints

1 ≤ N ≤ 1000, 1 ≤ M ≤ 1000; each word length is a positive integer no longer than M.

## Notes

The "20" in the penalty definition is the example's line length, not a constant: Sample 2 (M = 30, answer 146) only works with the penalty (M − actual length)². Every line is penalised, including the last one — there is no last-line exception in the statement, and the samples confirm the plain dynamic program (dp over prefixes, a line's cost is (M − its length)², lines must fit within M). As with 10013, the page does not state how test cases are terminated; the program reads cases until the input is exhausted (a "0 0" line also stops it).

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
