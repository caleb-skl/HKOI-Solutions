# 01077 — Course Registration

Source: https://judge.hkoi.org/task/01077 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

There are N students and M courses in a school. Each student can register for multiple courses and each course can have multiple students registered. The registration system is an online system, which means queries are processed online — that is, each query should be answered using the current database.

There are 4 types of queries:
- ADD s c: Student s adds course c to his/her registered course list. Note that if student s is already registered for course c, this query will be ignored.
- DROP s c: Student s drops course c from his/her registered course list. Note that if student s is not registered for course c, this query will be ignored.
- PRINTS s: Print the registered course list of student s.
- PRINTC c: Print the list of students registered for course c.

For each query, if it is PRINTS or PRINTC, the output should be the following.
- If the corresponding list is empty, output "NIL".
- Otherwise, output the list in ascending order of the IDs. The elements should be separated by a single space.

## Input

The first line contains three integers N, M and Q, denoting the number of students, the number of courses and the number of queries respectively. Each of the following Q lines contains a query in the format described above.

## Output

For each PRINTS or PRINTC query, output the answer on a separate line.

## Samples

Sample 1 input:
```
3 3 12
ADD 1 2
ADD 1 1
ADD 2 3
ADD 2 1
ADD 1 3
PRINTS 1
PRINTC 1
PRINTS 3
DROP 3 2
PRINTS 3
DROP 1 2
PRINTS 1
```
Sample 1 output:
```
1 2 3
1 2
NIL
NIL
1 3
```

## Constraints

1 ≤ N, M, Q ≤ 100000.

## Subtasks

- Subtask 1 (30 points): 1 ≤ N, M, Q ≤ 10
- Subtask 2 (30 points): 1 ≤ N, M, Q ≤ 100
- Subtask 3 (40 points): 1 ≤ N, M, Q ≤ 100000

## Notes

The archived program keeps the registration relation in both directions (student → courses and course → students) as sets, and sorts only when printing.

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
