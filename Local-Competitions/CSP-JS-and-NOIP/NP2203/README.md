# NP2203 — 邏輯表達式 (expr)

Source: CSP-J/S & NOIP, Local Competitions (https://judge.hkoi.org/task/NP2203). Time limit 1.000 s, memory 512 MB. File I/O: read from expr.in, write to expr.out. This task only accepts C++14 on the judge. (The problem statement is © China Computer Federation.)

## Problem

Evaluate a Boolean expression over {0, 1} with & (AND) and | (OR): parentheses first, & binds more tightly than |, equal precedence evaluates left to right. Evaluation uses C++-style short-circuiting: in a&b, if a = 0 then b is not evaluated (one &-short-circuit); in a|b, if a = 1 then b is not evaluated (one |-short-circuit). A short-circuit inside a subexpression that is itself skipped by an outer short-circuit is not counted. |s| ≤ 10⁶. Output the value, then the two short-circuit counts.

Samples: `0&(1|0)|(1|1|1&0)` → 1 and "1 2"; `(0|1&0|1|1|(1|1))&(0&1&(1|0)|0|1|0)&0` → 0 and "2 3".

## Answer

`solution.cpp` (C++17). The expression is parsed into an AST by an iterative shunting-yard parser (& precedence 2, | precedence 1, both left-associative), then evaluated with an explicit task stack — evaluate-left, then a decision task that either counts a short-circuit and pushes the decided value, or schedules the right subtree. Both phases are iterative, so nesting depth up to 10⁶ cannot overflow the call stack.

## Verification

Both samples reproduce. 300 random generated expressions against an independent recursive-descent evaluator in Python implementing the same short-circuit semantics (with token-skipping for unevaluated subtrees): value and both counts matched in all cases.
