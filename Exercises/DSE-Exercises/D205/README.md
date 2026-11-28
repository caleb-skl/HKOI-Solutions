# D205 — Prime factorization

Source: https://judge.hkoi.org/task/D205 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Prime factorize a given integer N: express N as a product of prime numbers in increasing order, using '=' between N and the product and '*' between the factors. The '*' operator is used even if the input number is prime (a prime N gives "N=N"). (Note: earlier loads on 28 Nov 2026 showed a different format using exponents and the × symbol, e.g. "60 = 2^2 × 3 × 5"; the version archived here is the stable one seen on repeated loads.)

## Input

A single integer N.

## Output

Output the prime factorization of N in the form N=f1*f2*... .

## Constraints

- 2 ≤ N ≤ 10^7

## Samples

### Sample 1

Input:
```
40
```

Output:
```
40=2*2*2*5
```

### Sample 2

Input:
```
17
```

Output:
```
17=17
```

### Sample 3

Input:
```
85
```

Output:
```
85=5*17
```

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
