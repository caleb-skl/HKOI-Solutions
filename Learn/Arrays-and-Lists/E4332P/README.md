# E4332P — Delete and Insert with List Methods (Python)

Source: https://judge.hkoi.org/task/E4332P · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Complete the supplied Python program using list methods: first delete the element at 1-based position P (del values[p−1]), then insert the fixed value V = 99 at 1-based position Q in the shortened sequence (values.insert(q−1, 99)); Q may be just past the last element, inserting at the end. (Note: the judge page's samples are inconsistent with its own statement — Sample 1's output as displayed, "10 30 99 40 50", contains a spurious trailing 50, since deleting position 2 from [10, 20, 30, 40] and inserting 99 at position 3 gives [10, 30, 99, 40]; and Sample 2 shows the value 5 inserted instead of the stated fixed 99. The page appears to randomise V between loads. The archived program follows the stated rule with V = 99.)

## Input

Line 1: N. Line 2: N space-separated integers. Line 3: P, the 1-based position to delete. Line 4: Q, the 1-based insertion position in the shortened sequence.

## Output

Output the resulting sequence on a single line, with elements separated by single spaces.

## Constraints

- 1 ≤ N ≤ 100
- -1,000,000 ≤ each Ai ≤ 1,000,000
- 1 ≤ P ≤ N
- 1 ≤ Q ≤ N (Q may address just past the end of the shortened sequence)

## Samples

### Sample 1

Input:
```
4
10 20 30 40
2
3
```

Output:
```
10 30 99 40 (per the stated rule; the page's displayed output adds a spurious trailing 50)
```

### Sample 2

Input:
```
4
10 20 30 40
4
4
```

Output:
```
10 20 30 99 (per the stated rule with V = 99; the page's sample shows 5 inserted instead)
```

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
