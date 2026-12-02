# ZPE02WD Test Statistics (using While-Do loop)

Source: School Hosted, ZPE02WD (https://judge.hkoi.org/task/ZPE02WD). Time limit 1.000 s, memory 256 MB. (The problem statement is © SKH Tsang Shiu Tim Secondary School.)

## Problem

Read test marks (each between −1 and 100) until the sentinel −1 is entered, prompting `Test n?` for each entry after the heading `Input test marks (enter -1 to stop input):`. Then print `Number of tests = {count}`, `Total mark = {total}` and `Average mark = {average}`, with the total and average shown to one decimal place (the formatting is shown only by the sample). The sentinel is not counted. Behaviour with zero tests is unspecified; the program prints an average of 0.0 rather than dividing by zero.

Sample: marks 52, 67, 91, 75, 64, −1 → 5 tests, total 349.0, average 69.8.

## Answer

Python program with a read-until-sentinel loop (the While-Do structure the title prescribes).

Verification: the printed sample reproduces exactly, including the six prompts (one per mark plus the one at which −1 is entered).
