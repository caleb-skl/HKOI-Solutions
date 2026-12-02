# NP1934 非回文串 (Non-Palindromic String)

Source: CSP-JS-and-NOIP group, NP1934. (The problem statement is © China Computer Federation.)
Problem page: https://judge.hkoi.org/task/NP1934 — the page notes “此題使用非官方測試數據” (unofficial test data). File I/O: `string.in` / `string.out`. Limits: 1 s, 256 MB.

## Problem

There are $n$ labelled lowercase letters ($3 \le n \le 3000$). Count the permutations $p$ of the labels for which the resulting string $S = c_{p_1} \dots c_{p_n}$ is **not** a palindrome, modulo $1\,000\,000\,007$. (Permutations producing the same string from different labels count separately.)

Samples: `aba` → `4`; `aabbbbcc` → `39168`.

## Answer

Answer $= n! - (\text{palindromic permutations})$. A palindromic string exists iff at most one letter has an odd count. In that case the first half of the string is an arrangement of the halved multiset, giving $\frac{(n/2)!}{\prod_c \lfloor cnt_c / 2 \rfloor!}$ distinct palindromic strings, and each is realised by $\prod_c cnt_c!$ labellings of its letter slots. So

$$\text{palindromic} = \frac{(n/2)!}{\prod_c \lfloor cnt_c/2 \rfloor!} \cdot \prod_c cnt_c!,$$

computed modulo the prime $1\,000\,000\,007$ with precomputed factorials and inverse factorials (all factorials are of numbers $\le 3000 < $ MOD, hence invertible). If two or more counts are odd, the palindromic term is 0.

Verification: both samples reproduce (`8! − 12 · 2!·4!·2! = 40320 − 1152 = 39168`); checked against brute-force enumeration of all index permutations on 8 strings (including all-equal letters, two-letter alphabets and an existing palindrome), 0 mismatches.
