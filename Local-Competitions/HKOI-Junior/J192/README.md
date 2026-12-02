# J192 Bigger, Better

Source: HKOI judge, Local Competitions — HKOI Junior (judge.hkoi.org/task/J192). (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

Given an array of N integers and K, choose K elements and replace each of them by the median of the chosen K (the middle element for odd K, the average of the two middle elements for even K), so that the total sum afterwards is as large as possible. Output the chosen values. N, K ≤ 5×10⁵.

## Answer

The gain is K·median − (sum of chosen), so for a fixed median we want the remaining chosen elements as small as possible. Sort the array. For odd K = 2t + 1 with the median at sorted position j, the best set is the t smallest elements, b[j] itself, and the t smallest elements above it; trying every j with prefix sums finds the optimum. For even K = 2t, the two middle elements can be taken adjacent in the sorted order — shifting the lower middle up to just below the upper one never decreases the gain, since it raises the median while raising the sum by less — flanked by the t − 1 smallest elements below the pair and the t − 1 smallest above it; again every pair is tried.

Validation: both samples reproduce, and 200 random small arrays agree with a brute-force search over all K-subsets. Nothing was submitted to the judge; solutions are written and tested locally only.
