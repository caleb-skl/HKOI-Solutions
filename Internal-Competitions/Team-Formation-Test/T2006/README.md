# T2006 Paper Cutting

Source: HKOI judge, Team Formation Test (judge.hkoi.org/task/T2006). Standard stdin/stdout task with a special judge (any valid pair of rectangles is accepted). (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

Cutting an L × W rectangle by the Euclidean procedure (repeatedly cut off the largest square that fits the shorter side) produces a multiset of squares. Given the multiset (at most 100 distinct sizes S_i ≤ 10^9 with counts C_i ≤ 10^9), find TWO rectangles whose dissections together produce exactly that multiset, or output "Impossible". If a solution exists, one exists with all dimensions ≤ 10^9. (The page rotates between two constraint/subtask tables; the statement and samples are the same.)

## Answer

For one rectangle, the dissection is rigid: if its distinct square sizes in increasing order are s_1 < s_2 < … < s_k, then the counts of all but the largest are forced by the chain relations s_{j+1} = c_j·s_j + s_{j−1} (with s_0 = 0) — equivalently, gluing the squares back in increasing order is deterministic, each next size having to equal the current glued rectangle's longer side. Only the largest size's count is free; it sets the final long side W = c_k·s_k + s_{k−1}.

The solver searches over how the sizes split between two such chains: processing sizes in increasing order, each chain's state is its last two sizes; a chain may take the current size only when the chain relation yields a positive integer count for its previous size (checked against the remaining count), or may start at that size. Counts of a size may split between the two chains. At the end, each size's leftover count must be exactly absorbed as the free count of the chain(s) ending there (≥ 1 per ending chain, and the resulting dimensions must be ≤ 10^9).

Validation: all three official samples are answered correctly (sample 2 with a different valid pair than the sample's). 300 multisets generated from random rectangle pairs are all solved and re-verified by forward simulation, and 250 random small multisets match an exhaustive rectangle-pair oracle exactly, including the "Impossible" verdicts. Nothing was submitted to the judge; solutions are written and tested locally only.
