# 20353 — Pesky Palindromes

Source: https://judge.hkoi.org/task/20353 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

A palindrome is a sequence of one or more characters that reads the same from the left as it does from the right. For example, Z, TOT and MADAM are palindromes, but ADAM is not. Your job is to write a program that reads a sequence of strings and for each string determines the number of UNIQUE palindromes that are substrings.

## Input

The input consists of a number of strings, one per line, each string of lower-case letters. The length of each string is less than 26 characters. The input ends with a line containing the single word "END".

## Output

For each input line, output one line containing the message:

The string 'input string' contains nnnn palindromes.

where input string is replaced by the actual input string and nnnn by the number of UNIQUE palindromes that are substrings. For input string ADAM, the UNIQUE palindromes are A, D, M and ADA, so the correct output would be: The string 'ADAM' contains 4 palindromes.

## Samples

Sample inputs and the corresponding counts (the sample table on the page shows only the number; the Output section above specifies the full sentence):

- `boy` → 3 (the unique palindromes are 'b', 'o' and 'y')
- `aaaa` → 4 ('a', 'aa', 'aaa' and 'aaaa')
- `ababa` → 5 ('a', 'b', 'aba', 'bab' and 'ababa')
- `baaaaab` → 8 according to the page

## Notes

The page exists in two variants: the stable one above (strings shorter than 26 characters, terminated by END), and a rarer one (strings of at most 255 characters, no END terminator, samples boy/adam/madam/tot — all consistent with the same counting rule). The archived program reads lines until END or end of input, so it covers both. One sample is wrong on the page: for 'baaaaab' (b + five a's + b) the distinct palindromic substrings are 'a', 'b', 'aa', 'aaa', 'aaaa', 'aaaaa' and 'baaaaab' — 7, not 8; the page's list also names 'baaaab', which is not a substring of 'baaaaab'. The archived program outputs 7 for that input. Footer on the page: "Copyright UVa Online Judge organizer. Task used under fair use as a license was not specified."

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
