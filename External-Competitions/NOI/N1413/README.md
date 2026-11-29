# N1413 - 消除遊戲 (Elimination Game)

Source: HKOI Judge — NOI 2014 (External Competitions / NOI). Output-only task; no limits shown on the page.

## Problem

An n × m grid holds digits 0–9 or blanks (−1). An operation chooses a simple path of l cells (l_min ≤ l ≤ l_max), adjacent step by step, all non-blank, the first digit non-zero; the digits in order form a number N. The operation scores l^{c_1} (if N is prime, else 1) plus l^{c_2} (if N is a palindrome, else 1); if both parts are 1 the operation scores 0 and changes nothing, otherwise the path's cells are blanked and each column's remaining digits fall down under gravity. At most K operations. If F = 1 the final score is the total divided by 2^d (rounded down), where d is the number of non-blank cells left; if F = 0 it is the total itself. The judge's ten input files are external (zip download), so no fixed outputs can be archived.

## Samples

On the page's 3×3 sample board a four-operation play scores 15 (numbers 37, 41, 22, 131). On the 1×3 sample (F = 1) the best final score is 4.

## Answer

See `solution.py`: a heuristic player reading one board instance from stdin in the documented format — it repeatedly searches (depth-first with an expansion cap) for the highest-scoring legal path, plays it, applies gravity, and stops when nothing scores or K operations are used. Its outputs were validated by an independent simulator (legality of every operation and the score computation): it reaches the best score 4 on the second sample and 13 on the first sample's board, and produces legal plays on random boards.

---
Statement summary based on the HKOI Judge task page. Copyright China Computer Federation.
