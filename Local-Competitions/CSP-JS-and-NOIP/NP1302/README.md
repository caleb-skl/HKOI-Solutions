# NP1302 表達式求值 (Expression Evaluation)

Source: CSP-JS-and-NOIP group, NP1302. (The problem statement is © China Computer Federation.)
Problem page: https://judge.hkoi.org/task/NP1302 — file I/O: `expr.in` / `expr.out`. Limits: 1 s, 128 MB.

## Problem

Evaluate an expression containing only non-negative integers (each at most $2^{31} - 1$), `+` and `*`, with no brackets and normal precedence, with up to $10^5$ operators. If the value has more than 4 digits, output only its last 4 digits with leading zeros dropped; otherwise output the value itself.

Samples: `1+1*3+4` → 8; `1+1234567890*1` → 7891 (value 1234567891); `1+1000000003*1` → 4 (value 1000000004, last four digits 0004).

## Answer

Two tracks in one left-to-right pass, respecting precedence by accumulating the current product term before adding it in. The first track computes the value modulo $10000$ exactly. The second computes a *saturated* value capped at $10000$ (where $10000$ means "at least $10000$"); since all operands are non-negative, saturation decides exactly whether the true value exceeds $9999$ (a saturated factor times an exact 0 stays 0). If the saturated total is below $10000$ it is the exact value and is printed; otherwise the modulo track — the last four digits as a plain integer, leading zeros dropped — is printed (a value whose last four digits are all zero prints `0`).

Verification: all samples reproduce; 60 random expressions, including operands up to $2^{31} - 1$ and zeros, matched exact evaluation in Python.
