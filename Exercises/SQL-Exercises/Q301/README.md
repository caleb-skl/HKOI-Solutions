# Q301 — Join: School lockers

Source: https://judge.hkoi.org/task/Q301 · Checker: column names: any; column order: must match; row order: any

## Problem

Write 4 SQL statements:

1. List locker numbers of all lockers in the 'East Wing'.
2. List names and class of all students in 'Secondary 5'. (class starts with '5')
3. List names of all students who have been assigned a locker, along with location of their locker.
4. Find name of student using locker number '1138'.

## Schema

Table `student` (primary key `student_id`): student_id (Integer), name (Character), class (Character, e.g. 5A).

Table `locker` (primary key `locker_number`): locker_number (Integer), location (Character, e.g. East Wing), occupant_id (Integer, foreign key to student.student_id).

## Sample data

```
student (student_id, name, class):
202301, Chan Tai Man, 5A
202302, Lee Siu Ming, 5B
202303, Wong Ka Lei, 4C
202304, Peter Jones, 5A

locker (locker_number, location, occupant_id):
1138, East Wing, 202301
1139, East Wing, 202304
2201, West Wing, 202302
```

## Expected result (on the sample data)

Statement 1 (locker_number): 1138; 1139.

Statement 2 (name, class): Chan Tai Man / 5A; Lee Siu Ming / 5B; Peter Jones / 5A.

Statement 3 (name, location): Chan Tai Man / East Wing; Peter Jones / East Wing; Lee Siu Ming / West Wing.

Statement 4 (name): Chan Tai Man.

## Notes

The judge rotates this task's dataset between page loads. An earlier variant seen on 28 Nov 2026 used a different schema and questions; the version archived here is the one that repeated on consecutive loads.

## Answer

See [`solution.sql`](./solution.sql) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
