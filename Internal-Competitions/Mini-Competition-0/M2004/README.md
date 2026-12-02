# M2004 Corona and Meetings

Source: [HKOI Online Judge — M2004](https://judge.hkoi.org/task/M2004) · Standard I/O · Time limit 1.000 s · Memory limit 1024 MB · Mini Competition 0.

## Problem

Delete exactly the unimportant meetings using statements `x =` (delete remaining meetings whose attendee count is a multiple of x) and `y <>` (delete those whose count is not a multiple of y); important meetings must survive every statement. Output any valid sequence (S ≤ N, x, y ≤ 10⁶) or `IMPOSSIBLE`. N ≤ 3×10⁵, A_i ≤ 10⁶.

Samples: one `4 <>`; `4 <>` then `8 =`; and an IMPOSSIBLE case.

## Answer

[solution.cpp](solution.cpp). Statements act per attendee-count value and safety depends only on the important values, so values are independent. With G = gcd of the important values, `G <>` is safe and deletes every unimportant value not divisible by G; a remaining value a (G | a) needs an `x =` whose x divides a but no important value — if some a has none, the task is impossible. (With no important meetings, `1 =` deletes everything.) Verified by simulating the emitted statements on random cases and cross-checking IMPOSSIBLE answers against the characterisation.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
