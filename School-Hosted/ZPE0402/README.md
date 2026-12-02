# ZPE0402 Reverse Pyramid Pattern

Source: School Hosted, ZPE0402 (https://judge.hkoi.org/task/ZPE0402). Time limit 1.000 s, memory 256 MB. (The problem statement is © SKH Tsang Shiu Tim Secondary School.)

## Problem

A modification of ZPE0401 (the page calls it "ZPE401") adding validation and a different pattern. Prompt `How many levels (5-10)?` repeatedly until an integer from 5 to 10 inclusive is entered: below 5 prints `Input at least 5 levels.`, above 10 prints `Input at most 10 levels.`, each followed by a fresh prompt. Then print a blank line and a reverse pyramid of `level` rows: row $i$ is $i$ leading spaces followed by $2(level - i) - 1$ copies of the letter `o`.

## Answer

Python program with a validation loop followed by the nested-loop pattern.

Verification: both samples reproduce exactly — sample 1 exercises the full validation sequence (4 and 3 rejected as too few, 12 as too many, 5 accepted) and the level-5 pyramid with its leading spaces; sample 2 is the level-6 pyramid.
