# D111 — Body Mass Index

Source: https://judge.hkoi.org/task/D111 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Body Mass Index is calculated as BMI = W / H², where W is the weight in kilograms and H is the height in metres. Output the BMI and its category: 'Underweight' if BMI < 18.5, 'Normal' if 18.5 ≤ BMI < 24, 'Overweight' if 24 ≤ BMI < 28, and 'Obese' if BMI ≥ 28.

## Input

One line: two numbers with one decimal place, W and H, separated by a space.

## Output

Line 1: the BMI with exactly 3 digits after the decimal point. Line 2: the category.

## Constraints

- 40 ≤ W ≤ 160
- 1 ≤ H ≤ 2.5

## Samples

### Sample 1

Input:
```
55.0 1.6
```

Output:
```
21.484
Normal
```

### Sample 2

Input:
```
68.4 1.5
```

Output:
```
30.400
Obese
```

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
