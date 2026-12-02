# NP1931 面積 (Area)

Source: CSP-JS-and-NOIP group, NP1931. (The problem statement is © China Computer Federation.)
Problem page: https://judge.hkoi.org/task/NP1931 — the page notes “此題使用非官方測試數據” (unofficial test data). File I/O: `area.in` / `area.out`. Limits: 1 s, 256 MB.

## Problem

Alice has a square of side $a$; Bob has a rectangle of length $b$ and width $c$. Compare the areas: print `Alice` if the square's area is strictly larger than the rectangle's, otherwise print `Bob` (rectangle larger, or equal areas).

Input: one line with integers $a, b, c$ ($1 \le a, b, c \le 10^9$). Output: `Alice` or `Bob`.

Samples:

- `5 4 6` → `Alice` ($25 > 24$)
- `7 5 10` → `Bob` ($49 < 50$)

## Answer

Compare $a^2$ with $bc$ in `__int128` (each product can reach $10^{18}$, which fits in 64 bits, but the wider type removes any doubt). Print `Alice` iff $a^2 > bc$.

Verification: both samples reproduce.
