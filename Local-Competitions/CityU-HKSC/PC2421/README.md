# PC2421 Guess the Scale

Source: CityU-HKSC group, PC2421. (The problem statement is © CityU Hong Kong Secondary School Coding Challenge. Hosted with permission.)
Problem page: https://judge.hkoi.org/task/PC2421 — standard I/O. Limits: 1 s, 256 MB.

## Problem

A solo has $N$ notes with pitches $P[i]$; pitches group into 12 pitch classes by remainder mod 12. Each of $M$ scales (listed easiest to hardest) contains a set of pitch classes; a note matches a scale if its pitch class is in the scale. Output the index of the scale with the most matching notes, breaking ties towards the easiest (smallest index). $N, M \le 10^5$.

Sample: pitch classes $9,9,9,11,1,1,1,11,9,9,6,4$ give match counts 6, 12, 12 for the three scales, so the answer is 2.

## Answer

Count the frequency of each of the 12 pitch classes once; each scale's score is the sum of frequencies over its classes ($\sum_j C_j \le 12M$ work in total). Track the best score with a strict improvement test so ties keep the earliest scale.

Verification: the sample reproduces; 30 random instances match per-note direct counting.
