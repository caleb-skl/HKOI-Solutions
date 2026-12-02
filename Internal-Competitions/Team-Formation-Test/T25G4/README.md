# T25G4 Grand School Award

Source: HKOI judge, Team Formation Test (judge.hkoi.org/task/T25G4). Interactive task, 1 s / 256 MB; the statement was identical on all four page loads on 2026-11-30 (no variant rotation observed for this task).

## Problem

There are T test cases (1 ≤ T ≤ 100). In each case, N students (3 ≤ N ≤ 90) each hold exactly one medal: Gold (5 points), Silver (2 points) or Bronze (1 point), and each kind is awarded to at least one student. The medals are fixed in advance (the grader is not adaptive). The only operation is a comparison: output `? KA a1 … aKA KB b1 … bKB` with two disjoint groups A and B, and read `<`, `>` or `=`, comparing the total points of A against B. When all medals are known, output `! s` with the medal string (s_i ∈ {G, S, B}). Scoring: subtasks 1–3 give full marks for at most 100 comparisons per case (otherwise 0); subtask 4 gives 60 points for K ≤ N comparisons, decaying through K = N+1 (54), N+2 (48), N+3 (44), up to N+10 (40), up to 2N (24), up to 3N (18), up to 1000 (12).

Sample: T = 2 with medal strings GSGSB and GSB is accepted.

## Answer

Only singleton comparisons are used. The key observation is that three students with pairwise distinct medals must be Bronze < Silver < Gold in that order, so a single chain of three distinct values identifies all three types at once.

Maintain representatives lo < hi of two distinct values (found by comparing student 1 against the others until a different medal appears; everyone compared before that equals student 1). Each subsequent student y is compared first against the representative whose equal-class is currently larger (so the majority type usually costs one comparison):

- `=` with a representative: y shares its medal; record the class.
- y strictly below lo, strictly above hi, or strictly between lo and hi: the chain is complete — in the first case (y, lo, hi) = (B, S, G), in the second (lo, hi, y) = (B, S, G), in the third (lo, y, hi) = (B, S, G). Every recorded student is now classified.
- Otherwise y equals the other representative (checked with a second comparison) and is recorded.

Once the chain is pinned, a Silver student is known, and each remaining student is classified by exactly one comparison against it (`>` → G, `=` → S, `<` → B).

Comparison count: if student 1 is Silver, or a chain appears early, the total is N − 1 or barely above. The worst case is at most 2N − 3 (each student is the subject of at most two comparisons before the chain pins, at most one after), reached only when two medal types fill almost the whole case and the third type appears at the very end. Measured with a local interactor (fixed medal strings, protocol-checked): exhaustive over all valid strings for N = 3..7 (2,538 cases, worst 11 = 2N − 3 at N = 7); 400 subtask-2-style cases at N = 90 (first three students G, S, B) always used exactly 89; 400 subtask-3-style cases (all types within the first 7 students) used at most 93; 500 uniform random cases at N = 90 averaged 90.8 (max 104); 3,000 mixed random/skewed/adversarial cases at N = 90 averaged 98.5 (max 143). So the structural subtasks stay well under the 100-comparison cap; for the general subtask the count is typically around N (the 60/54/48-point bands) and in the worst case within the K ≤ 2N band. All 6,838 test cases were answered correctly.
