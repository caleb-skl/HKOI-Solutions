# ZPE07 Test Marks Handling

Source: School Hosted, ZPE07 (https://judge.hkoi.org/task/ZPE07). Time limit 1.000 s, memory 256 MB. (The problem statement is © SKH Tsang Shiu Tim Secondary School.)

## Problem

The page carries no prose question at all ("For details, refer to the question" — with no question attached); the task is defined by its suggested-code skeleton and its single sample. For six fixed students (John Chan, Tim Tong, Regina Lau, Danny Tsang, Roy Leung, Jo Lee), prompt `Enter the three test marks for {name} :` and read three marks per student. Then print a blank line, `Students failed:`, and the names of the students whose average mark is less than 50 (the threshold appears only in a code comment; the sample cannot distinguish < 50 from ≤ 50). Then a blank line and `{name} got the lowest average mark ({average})` for the student with the lowest total — the skeleton tracks the lowest total while the printed quantity is the average to one decimal place; the two rankings coincide because every student has three tests. A unique lowest student is assumed (code comment).

One contradiction is resolved in favour of the sample: the skeleton shows a `print()` inside the input loop, which would put a blank line after every student's entry, but the sample shows the six prompts on consecutive lines, so the program prints no blank lines there.

Sample: totals 188, 152, 206, 128, 141, 217 → failed: Danny Tsang (42.7) and Roy Leung (47.0); lowest: Danny Tsang, printed as `Danny Tsang got the lowest average mark (42.7)`.

## Answer

Python program following the skeleton's structure with the sample's behaviour.

Verification: the single sample reproduces exactly, line for line.
