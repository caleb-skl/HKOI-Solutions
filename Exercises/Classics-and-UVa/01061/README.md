# 01061 — Record Validator

Source: https://judge.hkoi.org/task/01061 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Write a program that will read a line containing fields separated by commas. There should be 6 fields in each line and hence 5 commas, no more and no less. Some fields may be blank; we wish to know how many of them. You may assume that no line contains more than 60 characters.

Determine how many commas the line contains. If it does not contain exactly 5 commas write Invalid, otherwise determine how many empty fields there are and write this number.

## Input

A line containing fields separated by commas; no line contains more than 60 characters.

## Output

If the line does not contain exactly 5 commas, write "Invalid"; otherwise write the number of empty fields.

## Samples

Sample 1 input:
```
Name,Address1,Address2,Address3,City,Country
```
Sample 1 output:
```
0
```

Sample 2 input:
```
Name,Address1,Address2,City,Country
```
Sample 2 output:
```
Invalid
```

Sample 3 input:
```
Name,Address1,Address2,,City,Country
```
Sample 3 output:
```
1
```

Sample 4 input:
```
Name,Address1,Address2, ,City,Country
```
Sample 4 output:
```
1
```

## Constraints

No line contains more than 60 characters.

## Notes

Sample 4 shows that a field containing only spaces counts as empty, although the statement does not say so explicitly; the archived program therefore treats a field as empty when it is blank or whitespace-only.

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
