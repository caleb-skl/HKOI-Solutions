# S223 — Pixel Math Puzzle

Source: HKOI Senior, Local Competitions (https://judge.hkoi.org/task/S223). Time limit 1.000 s, memory 256 MB. (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

Given an equation string S (length ≤ 12, exactly one `=`), each character may be replaced by any character reachable by turning off pixels of the original, per the statement's table (digits stay digits, operators stay operators, `=` is fixed). Output any reachable string that is a correct equation (same length and layout), or `Impossible`. Division is exact rational division (sample: `1/3 = 80/240`); leading zeros are allowed (sample output contains `02`).

## Answer

`solution.cpp` (C++20). The token pattern is fixed by the input, but the precedence structure is not: a `-` may become `/` (merging two terms) and a `/` may become `+` (splitting a term). The solver therefore evaluates each side with a left-to-right state DP over pairs (E, T) — value so far = E + T, where T is the current open term carrying its sign — enumerating every achievable rational value with a witness string, using exact reduced fractions. A common value on both sides gives the answer. Division by zero branches are discarded. Two fallbacks handle numbers whose digit options explode combinatorially (e.g. ten `1`s): a combination-count pre-check bails out of enumeration instantly, a single-number side is matched digit-by-digit against the other side's values, and two single-number sides are reconciled digit-by-digit from the right. Unary minus is not part of the grammar (a side must start and end with a number); this matches the statement's samples.

## Verification

All 4 judge samples produce valid correct equations (sample 2's output differs from the page's but is a valid reachable equation). Verdicts match a full brute-force enumeration of all reachable strings on 500 random short inputs, and every non-`Impossible` output on 300 random length-9–12 inputs was independently validated (reachability per character + exact rational equality). Pathological inputs such as `1111111111=1` are answered instantly via the digit-matching fallback.
