# NP1801 標題統計 (Title Statistics)

Source: CSP-JS-and-NOIP group, NP1801. (The problem statement is © China Computer Federation.)
Problem page: https://judge.hkoi.org/task/NP1801 — file I/O: `title.in` / `title.out`. Limits: 1 s, 256 MB.

## Problem

Count the characters of an essay title, excluding spaces and newline characters. The title may contain upper- and lowercase letters, digits, spaces and newlines.

Samples: `234` → 3; `Ca 45` → 4.

## Answer

Read the whole input file and count every byte that is not a space or a newline character (`\n` or `\r`). (The statement's tiers all bound $|s| \le 5$, but reading the entire file is safe for any length and also covers titles containing newlines.)
