# M17A7 Morse Code

Source: Internal Competitions / Brain Teasers — M17A7 Morse Code (2017 April Fool's Contest, author cmli). 1 s / 256 MB.

## Problem — as printed, and as deduced

Input: N (1 ≤ N ≤ 50), then N strings, each the Morse code of a letter or digit. Output: one integer. No rule is printed. The four samples decode to words — `..--- - .. -- . ...` = "2TIMES" → 10; `-.. --- -` = "DOT" → −1; `-- .. -. ..- ...` = "MINUS" → 12; `-.. .- ... ....` = "DASH" → 18 — and the rule that fits all four, verified in code, is a direct count over the raw strings:

**answer = 2 × (number of dots) − (number of dashes)**

(2TIMES: 8 dots, 6 dashes → 10; DOT: 2, 5 → −1; MINUS: 8, 4 → 12; DASH: 10, 2 → 18.)

## Answer

`solution.cpp` counts dots and dashes across all N strings and outputs 2·dots − dashes.

File: `solution.cpp` (C++17).
