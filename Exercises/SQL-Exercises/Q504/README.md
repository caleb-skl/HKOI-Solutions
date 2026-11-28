# Q504 — University course enrollment

Source: https://judge.hkoi.org/task/Q504 · Checker: column names: any; column order: must match; row order: any

## Problem

Write 5 SQL statements:

1. List the names of all courses offered by the Computer Science department.
2. Find the names of all students majoring in Data Science and list them in alphabetical order.
3. Calculate the average grade for the course CS101 in the Fall 2023 semester.
4. List the names of courses that had at least 4 students enrolled in the Fall 2023 semester.
5. Find the name(s) of any student who has enrolled in a Computer Science course but is not majoring in Computer Science. Each student should only appear once.

## Schema

Table `student` (primary key `student_id`): student_id (Integer), name (Character), major (Character).

Table `course` (primary key `course_id`): course_id (Character), course_name (Character), department (Character).

Table `enrollment` (primary key `student_id` + `course_id` + `semester`): student_id (Integer, foreign key), course_id (Character, foreign key), semester (Character), grade (Integer).

## Sample data

```
student (student_id, name, major):
1, Alice, Computer Science
2, Ben, Data Science
3, Cathy, Data Science
4, David, Mathematics

course (course_id, course_name, department):
CS101, Introduction to Programming, Computer Science
DS202, Data Analysis, Data Science
CS303, Advanced Databases, Computer Science
MA101, Calculus I, Mathematics

enrollment (student_id, course_id, semester, grade):
1, CS101, Fall 2023, 85
2, DS202, Fall 2023, 88
4, CS101, Fall 2023, 75
```

## Expected result (on the sample data)

Statement 1 (course_name): Introduction to Programming; Advanced Databases.

Statement 2 (name, alphabetical): Ben; Cathy.

Statement 3 (average_grade): 80.

Statement 4 (course_name): empty — no course had 4 or more students in Fall 2023 (CS101 had 2).

Statement 5 (name): David.

## Notes

The judge rotates this task's sample dataset between page loads. An earlier dataset seen on 28 Nov 2026 gave different sample rows and expected results; the statement wording and schema were identical. The version archived here is the one that repeated on consecutive loads.

## Answer

See [`solution.sql`](./solution.sql) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
