# 01063 — Registration Plates

Source: https://judge.hkoi.org/task/01063 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

In Hong Kong, each car has a registration plate, which consists of two letters followed by up to 4 digits. For example, the registration plate for a car can be AA1, AB23, NZ3868 or ZZ9999. One day, your friend found a car with the registration plate NZ3868. Unfortunately, he is not sure whether he has recorded the plate correctly. Given a list of registration plates which are all "close" to the plate that he has recorded, write a program to find the registration plate(s) which are the closest to the plate that he has recorded.

More precisely, the number of positions in which the two plates differ is used to measure the closeness of the two plates. If the number of positions in which the two plates differ are the same, then the sum of the absolute difference of the two plates in the different positions is used to measure the closeness of the two plates. Note that the absolute difference of two letters is the absolute difference of their positions in the alphabet (for example, the absolute difference between 'A' and 'C' is 2), and the absolute difference of two digits is the absolute difference of their values.

## Input

The first line of the input contains the target registration plate, which consists of two upper-case English letters followed by 4 digits. The second line contains an integer n, the number of registration plates in the list. Each of the next n lines contains a registration plate, which consists of two upper-case English letters followed by 4 digits.

## Output

Output all registration plates which are closest to the given registration plate. If more than one registration plates have the same number of different positions and the same sum of the absolute differences in the different positions, then all of these should be outputted in the same order as in the input.

## Samples

Sample 1 input:
```
NZ3868
2
NZ3768
NZ3859
```
Sample 1 output:
```
NZ3768
```

Sample 2 input:
```
NZ3868
2
NY3869
NZ3969
```
Sample 2 output:
```
NY3869
NZ3969
```

Sample 3 input:
```
NZ3868
2
NZ3969
NZ3669
```
Sample 3 output:
```
NZ3969
```

Sample 4 input:
```
AA0001
2
AA0002
AB0001
```
Sample 4 output:
```
AA0002
AB0001
```

## Notes

The introduction says plates have "up to 4 digits" (AA1, AB23), but the Input section fixes every plate at exactly two letters followed by 4 digits, and the archived program follows the Input section. Closeness is the pair (number of differing positions, sum of absolute differences over the differing positions), compared lexicographically.

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
