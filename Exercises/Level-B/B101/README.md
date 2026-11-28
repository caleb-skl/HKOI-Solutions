# B101 — Hash Table

Source: https://judge.hkoi.org/task/B101 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Implement a hash table with M buckets (at most one key per bucket) and hash function h(x) = x mod M, with linear probing. Operations: INSERT x — insert x into the first empty bucket at or after i = x mod M (wrapping around); if the table is full, insert x into bucket x mod M (overwriting). DELETE x — delete the first key at or after bucket i that is equal to x, if any. FIND x — if bucket i is empty, return 0; otherwise find the first key at or after bucket i equal to x and return the position (index) of its bucket, or 0 if there is none. CHECK x — if x is in the table, return the position of the bucket containing x, otherwise return 0. (See the Notes: the printed samples do not fully follow these rules.)

## Input

The first line contains two integers M and Q, the number of buckets and the number of operations. Each of the following Q lines contains one operation. The key x satisfies 1 ≤ x ≤ 10^9.

## Output

For each FIND and CHECK operation, print the answer on a separate line.

## Samples

Sample 1 input:
```
10 13
INSERT 18
INSERT 23
INSERT 27
INSERT 10
INSERT 5
INSERT 17
FIND 23
FIND 10
FIND 19
DELETE 27
DELETE 19
FIND 27
CHECK 17
```
Sample 1 output:
```
3
0
0
7
```

Sample 2 input:
```
5 10
INSERT 9
INSERT 4
INSERT 14
INSERT 19
INSERT 24
INSERT 29
INSERT 34
FIND 24
CHECK 29
```
Sample 2 output:
```
4
4
```

## Constraints

1 ≤ M ≤ 1000; 1 ≤ Q ≤ 10^5; 1 ≤ x ≤ 10^9.

## Notes

**The printed samples do not follow the stated rules.** Sample 1 has five FIND/CHECK operations but only four output lines; under the stated rules the outputs are 3, 0, 0, 0, 9 — the page's last line is 7, although INSERT 17 probes past buckets 7 (27) and 8 (18) to bucket 9, so CHECK 17 should return 9, not 7. Sample 2 is further off: linear probing puts 9, 4, 14, 19, 24 into buckets 4, 0, 1, 2, 3; the table is then full, INSERT 29 overwrites bucket 4 and INSERT 34 overwrites it again, so the stated rules give FIND 24 → 3 and CHECK 29 → 0, but the page shows 4 and 4. No consistent reading of the rules was found that reproduces both samples (the value 4 in Sample 2 equals x mod M for both queried keys, and 7 in Sample 1 equals 17 mod 10, which hints the sample generator may have printed home buckets — but that reading fails Sample 2's CHECK 29, since 29 has been overwritten by 34). The archived program implements the rules exactly as written in the statement; this note records the discrepancy. The statement's INSERT formula is also garbled on the page ("insert x into bucket (i + x) mod M"), where the surrounding text describes the first empty bucket at or after i. Searches here scan the whole circle from h(x), exactly as the statement's "at or after bucket i" describes, so deletions cannot hide a key whose probe chain crossed the emptied bucket.

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
