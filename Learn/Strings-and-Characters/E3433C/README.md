# E3433C — Update Characters by Reference (C++)

Source: https://judge.hkoi.org/task/E3433C · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Complete the supplied C++ program to replace every occurrence of character A in S with character B, modifying the characters in place using a range-based for loop with a reference variable: the fix inside the TODO region is to declare the loop variable as `char& c` so assignments change the string itself.

## Input

Line 1: the string S. Line 2: two space-separated characters A and B.

## Output

Output the modified string S on a single line.

## Constraints

- The string has 1 to 100 characters
- S, A and B are lowercase English letters

## Samples

### Sample 1

Input:
```
banana
a o
```

Output:
```
bonono
```

### Sample 2

Input:
```
hello
x y
```

Output:
```
hello
```

## Answer

See [`solution.cpp`](./solution.cpp) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
