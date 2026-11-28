# 05053 — Cashiers

Source: https://judge.hkoi.org/task/05053 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

As a branch manager, it is your responsibility to make sure that the supermarket you manage opens from 0:00 (midnight) to 24:00 (midnight of the next day), and there is at least one cashier on duty at any time. Currently you have N applicants, each of them has specified when they can start work (start time S_i) and when they finish work (end time E_i), both in minutes after midnight. An applicant can only work from their start time to their end time (inclusive). He can, however, take breaks during their work shift, and it is also possible for them to only work for a portion of their shift. In particular, they can start work later than their start time, or leave earlier than their end time. For example, if an applicant has start time 100 and end time 200, then he can choose to work from 120 to 180, or from 100 to 200, or any other interval between 100 and 200. But, in any case, the applicant must work at least 480 minutes in a day. Moreover, the applicant will only work for one single continuous interval. The supermarket needs to open from 0:00 to 24:00, and it is possible that some applicants are not hired. Your job is to hire the minimum number of applicants such that every minute of the day is covered by at least one cashier. If it is impossible, you should output -1.

## Input

The first line of the input contains an integer N, the number of applicants. Then N lines follow, each containing two integers S_i and E_i, the start and end times of the i-th applicant. (0 ≤ S_i < E_i ≤ 1440, 1 ≤ N ≤ 100000.)

## Output

Output a single integer, the minimum number of applicants you need to hire. If it is impossible, output -1.

## Samples

Sample 1 input:
```
4
0 480
480 480
960 480
120 240
```
Sample 1 output:
```
3
```

Sample 2 input:
```
1
0 480
```
Sample 2 output:
```
-1
```

## Constraints

0 ≤ S_i < E_i ≤ 1440, 1 ≤ N ≤ 100000; each hired applicant works one continuous interval of at least 480 minutes inside [S_i, E_i].

## Notes

An applicant is usable only when E_i − S_i ≥ 480; a hired applicant whose availability starts at or before the currently covered minute t can extend coverage to E_i (start at any a with S_i ≤ a ≤ min(t, E_i − 480) and work [a, E_i]). The classic covering greedy — repeatedly hire the usable applicant with the largest E_i among those with S_i ≤ t — is optimal, and the archived program implements it with a sweep line and a max-heap. One oddity: in Sample 1 the pairs "480 480" and "960 480" violate the stated S_i < E_i; reading the second number of those pairs as the length of the availability window (so 480–960 and 960–1440) makes the sample consistent, and the archived program applies exactly that reading whenever E_i ≤ S_i. The statement's remark about taking breaks contradicts the single-continuous-interval requirement; the interval reading is the one consistent with the samples.

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
