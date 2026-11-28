# D501 — Heung Shing Bank

Source: https://judge.hkoi.org/task/D501 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

The Heung Shing Bank stores customer account transactions in a file. Initially the account balance is 0 dollars. Each transaction is a non-zero integer on its own line, in order: a positive integer x means the customer deposited x dollars, and a negative integer −x means the customer withdrew x dollars. It is guaranteed that the balance never becomes negative. Read the transaction history and display the final balance. SPECIAL I/O: the input is stored in the file account.txt; output goes to standard output. (The archived program reads account.txt when the file is present and falls back to standard input otherwise, which makes no difference on the judge.)

## Input

File account.txt: line 1 is N, the number of transactions; the following N lines each contain one transaction x_i.

## Output

Output one integer: the final balance of the account.

## Constraints

- 0 ≤ N ≤ 100
- −1000 ≤ x_i ≤ 1000, x_i ≠ 0
- The balance never becomes negative

## Samples

### Sample 1

Input:
```
5
8
20
-5
4
-10
```

Output:
```
17
```

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
