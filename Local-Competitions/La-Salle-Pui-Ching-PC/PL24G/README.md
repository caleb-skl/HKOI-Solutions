# PL24G Gemini Intrusion

Source: La-Salle-Pui-Ching-PC group, PL24G. (The problem statement is © La Salle-Pui Ching Programming Challenge.)
Problem page: https://judge.hkoi.org/task/PL24G — standard I/O. Limits: 0.5 s, 256 MB. Special judge: the output is scored against a hidden reference summary.

## Problem

Read a pre-processed problem statement ($N$ lowercase words) and output a "summary" of $s$ words, $1 \le s \le 25$. The summary is compared with one produced by Gemini 1.5 Pro (temperature 0, fixed prompt asking for a 20–25 word sentence). If Gemini's summary has $k$ words, the score is the number of identical-word pairs $\sum_w \text{cnt}_{G}(w) \cdot \text{cnt}_{Y}(w)$ — multiplicities multiply — and the output is accepted iff the score is at least $k/3$. There are 10 test cases: the 2 samples plus 8 hidden ones whose statements come from the 1st–8th La Salle–Pui Ching Programming Challenge.

## Answer

The scoring rule is the vulnerability, in the spirit of the task's sibling PL23G: a pair count multiplies multiplicities, so repeating the words no English summary can avoid is worth far more than writing a real summary. The program ignores the statement and always outputs the same 25 words:

`the`×8, `a`×4, `of`×3, `is`×3, `to`×2, `and`×2, `in`×1, `for`×1, `with`×1.

Against the two known Gemini summaries this scores 16 pairs (threshold $15/3 = 5$) on sample 1 and 22 pairs (threshold $17/3 \approx 5.67$) on sample 2 — a 3–4× margin. Even a hypothetical summary containing just one "the", one "a" and one "is" would score $8 + 4 + 3 = 15 \ge 25/3$, the largest possible threshold, so the basket is robust to whatever the hidden statements are.

Verification: the pair counts above were recomputed in code from the Gemini summaries printed in the problem's sample explanations.
