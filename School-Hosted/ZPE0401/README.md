# ZPE0401 Square Pattern with two symbols

Source: School Hosted, ZPE0401 (https://judge.hkoi.org/task/ZPE0401). Time limit 1.000 s, memory 256 MB. (The problem statement is © SKH Tsang Shiu Tim Secondary School.)

## Problem

Prompt `How many levels (5-10)?` and read the number of levels (5–10; no validation is specified for this task). Print a blank line, then a level × level square whose row $i$ ($i = 0, \dots, level-1$) is $i$ asterisks followed by $level - i$ copies of the letter `o`. (The page never states whether the second symbol is the letter `o` or the digit `0`; the program follows the rendered glyph `o`. The blank line after the prompt appears in both samples but is explained nowhere on the page.)

## Answer

Python program with the nested-loop structure the page's skeleton prescribes.

Verification: both samples (levels 7 and 8) reproduce exactly.
