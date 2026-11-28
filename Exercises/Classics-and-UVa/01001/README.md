# 01001 — TeX Processing

Source: https://judge.hkoi.org/task/01001 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

In TeX, a `"` character is used for both opening and closing double quotation marks. The first `"` in the text is an opening mark and is changed to ` `` ` (two backticks); the second is a closing mark and is changed to `''` (two apostrophes); the third is opening again, and so on. Every other character — including `` ` ``, `'`, `\` and the TeX commands `\par`, `\thinspace`, `\begin`, `\end`, `\input` — is left unchanged. Process the whole input file; its last line is `\endinput`.

## Input

The input is a TeX file whose last line is `\endinput`.

## Output

Output the whole file with the conversion applied.

## Samples

Sample 1 input:
```
There is no "q in this sentence. \par
"Talk child," said the unicorn.
She s\"aid, "\thinspace `Enough!', he said."
\endinput
```
Sample 1 output:
```
There is no q in this sentence. \par
``Talk child,'' said the unicorn.
She s\"aid, ``\thinspace `Enough!', he said.''
\endinput
```

## Constraints

No constraints are stated on the page.

## Notes

**The sample's first line contradicts the stated rule.** The rule converts the first `"` of the file to ` `` `, so line 1 should read `There is no ``q in this sentence. \par`; the sample output instead deletes that quote entirely (`There is no q in this sentence. \par`) and does not count it in the alternation (line 2 still opens with ` `` `). The archived program follows the stated rule — lines 2–4 of the sample are reproduced exactly, line 1 differs as described. The sample also shows that `\"` is passed through unchanged and does not toggle the alternation, which the archived program implements by copying a backslash together with the following character.

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
