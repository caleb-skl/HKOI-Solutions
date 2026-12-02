# T221 Song List

Source: HKOI judge, Team Formation Test (judge.hkoi.org/task/T221). C++17 function task; template/grader zip `song.zip`. (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

Songs are numbered 1 to 10^18; the genre of song i is the leading digit of i (genres 1–9). Given required counts A_1, …, A_9 with sum S (1 ≤ S ≤ 10^16), find any segment [l, r] whose songs have exactly those genre counts, or report that none exists. Implement `pair<int64, int64> find_segment(int64 A[9])` (the template passes a `std::vector<long long>`), returning (l, r) or (−1, −1).

Samples: [10,0,0,0,0,0,0,0,0] → (10, 19); [10,2,0,1,1,1,1,1,1] → (4, 21); [0,0,4,2,0,3,1,9,2] → (−1, −1).

## Answer

Let 10^m ≤ S < 10^{m+1}. Split the positive integers at scale m into blocks B_j = [j·10^m, (j+1)·10^m), j ≥ 1; each block is monochromatic with digit lead(j). A segment with l ≥ 10^m touches a first block j0 (taking its last x elements, 1 ≤ x ≤ 10^m), then T whole blocks, then a last block j1 = j0+T+1 (taking its first y elements), where T = (S−x−y)/10^m ≤ 9. For boundary digits dL = lead(j0), dR = lead(j1), the congruences A_g = x·[g=dL] + 10^m·F_g + y·[g=dR] determine x and y uniquely (or x+y, in two possible values, when dL = dR) and hence the interior block-count vector F. What remains is a finite search for a block index j0 whose next T+2 block digits realise (dL, F, dR): j0 is enumerated by the scale of its digit run and its offset from the run's end (an offset beyond T+2 forces the all-dL pattern, which is enumerated too). Segments with l < 10^m are handled separately by splitting at 10^m: the low part is a suffix of [1, 10^m) determined by the scale and leading digit of l plus one "take" parameter, the high part starts exactly at the block boundary 10^m, and the digit equations pin the take down (or confine it to an interval when it cancels). A segment using a single genre is placed inside one block at a large enough scale directly. Every candidate is verified with an exact O(digits) leading-digit counting function before being returned, so a returned segment is always correct; the searches above cover all cases, so (−1, −1) is returned only when no segment exists.

Validation: all 3 official samples pass (including the infeasible third sample). Tests: ~10,700 feasible small windows (l ≤ 1500, S ≤ 150) all solved with verified windows; 300 random small count vectors agree with a brute-force search over l ≤ 30,000 (no missed solutions, no invalid windows); 400 random large feasible windows (S up to 10^16, l up to 10^18) all solved and verified by the counting function. Nothing was submitted to the judge; solutions are written and tested locally only.
