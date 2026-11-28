# D102 — Bus fare

Source: https://judge.hkoi.org/task/D102 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

In Hong Kong, children under the age of 12 can ride the bus at half fare. If the half fare is not exact, it is rounded up. (Note: the statement's worked example says the $9.3 fare is "rounded up to $5", but Sample 1 and the output specification — "in 1 decimal place" — show it rounded up to one decimal place, $4.7; the archived program follows the samples and the output specification. An earlier load on 28 Nov 2026 showed a different group-fare variant of this task.)

## Input

The input is a real number F, the original price of the ticket.

## Output

Output the fare after half price, rounded up to 1 decimal place, printed with 1 decimal place.

## Constraints

- 0 < F ≤ 100

## Samples

### Sample 1

Input:
```
9.3
```

Output:
```
4.7
```

### Sample 2

Input:
```
4.0
```

Output:
```
2.0
```

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
