# E3616P — Split at a Separator (Python)

Source: https://judge.hkoi.org/task/E3616P · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

A string s and a separator character sep are given. Split s at every occurrence of sep and print each part on its own line. The separator itself is not printed; consecutive separators, a leading separator or a trailing separator produce empty parts (empty lines); if s contains no separator, print the whole string on one line. On the judge page the inputs are described as fixed values stored in variables; the archived program reads them from standard input in the order shown in the samples.

## Input

Two lines: the string s, then the separator character sep.

## Output

Print each part of the string on its own line, in order.

## Constraints

- The string has length at most 1000
- Printable ASCII characters (codes 32 to 126) only
- sep is a single printable ASCII character, not a newline

## Samples

### Sample 1

Input:
```
apple,banana,cherry
,
```

Output:
```
apple
banana
cherry
```

### Sample 2

Input:
```
a;;b;
;
```

Output:
```
a

b

```

### Sample 3

Input:
```
hello
,
```

Output:
```
hello
```

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
