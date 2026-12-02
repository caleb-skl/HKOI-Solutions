# M21A3 Guess the Leader

Source: Internal Competitions / Brain Teasers — M21A3 Guess the Leader. 1.000 s / 256 MB.

## Problem — as printed, and as deduced

The page gives no rule, only: input is T, then T non-negative integers of at most 20 digits, possibly with leading zeros; output one integer per case, of the same length (leading zeros preserved in the sample). The deduced rule: read the number as a digit string; the output's i-th digit is the **leader of the prefix ending at i — the most frequent digit in that prefix, with ties broken in favour of the largest digit**.

Verified digit by digit against all six sample cases, e.g. 3141592653 → 3341111155: the leader runs 3 (only digit), 3 (tie 3/1 → larger), 4 (three-way tie → largest), then 1 takes the lead with two occurrences and holds it until 5 ties it 2–2 at the ninth digit (tie → larger digit 5) and keeps it on the final tie. Also 9876543210 → 9999999999 (all prefixes tied, so the largest digit seen so far — always 9 — leads) and 0123456789 → itself (each new digit is the largest of a tied prefix). The filed program reproduces every sample output exactly.

File: `solution.cpp` (C++17).
