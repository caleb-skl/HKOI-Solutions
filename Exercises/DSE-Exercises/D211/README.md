# D211 — Election Leader

Source: https://judge.hkoi.org/task/D211 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

There are N candidates, each with a name and a score (the number of votes he/she gets). The candidate with the highest score is the leader. If two or more candidates are tied as the leader, output "Draw". (The page's description mentions five candidates A–E and N voters, but its input specification and samples use N named candidates with scores, which is what the archived program follows.)

## Input

Line 1: N, the number of candidates. The next N lines each contain a candidate's name (a string of English letters) and score.

## Output

Output the name of the leader, or "Draw" if two or more candidates are tied for the highest score.

## Constraints

- 1 ≤ score ≤ 100

## Samples

### Sample 1

Input:
```
3
Alice 50
Bob 40
Cathy 20
```

Output:
```
Alice
```

### Sample 2

Input:
```
3
Alice 50
Bob 50
Cathy 20
```

Output:
```
Draw
```

### Sample 3

Input:
```
3
Alice 40
Bob 40
Cathy 30
```

Output:
```
Draw
```

### Sample 4

Input:
```
3
Alice 40
Bob 30
Cathy 50
```

Output:
```
Cathy
```

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
