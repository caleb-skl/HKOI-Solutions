# T202 Let's Lift String Swiftly

Source: HKOI judge, Team Formation Test (judge.hkoi.org/task/T202). Standard stdin/stdout task. (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

Given strings S and T (lowercase, lengths and Q up to 3×10^5) and Q cost pairs (C_i, D_i), find for each pair the minimum cost of converting S into T with: one free rearrangement of S at the start; insertions, where inserting after the x-th character of the current string costs x·C (inserting at the front is free); and deletions, where deleting the x-th character costs x·D.

## Answer

Keep a subsequence K of T whose characters are available in S's multiset; delete the rest of S and insert the rest of T. Deleting is cheapest with all unwanted characters rearranged to the front and deleted left to right: cost D·(|S| − |K|). Inserting the missing characters of T from right to left costs C·cross(K), where cross(K) counts pairs (kept character before a missing character) in T. Writing the kept positions as p's, cross(K) = Σ_{k ∈ K} (|T| − pos_k) − |K|(|K| − 1)/2, so for a fixed |K| = t the best K keeps the t rightmost keepable positions of T (scanning T right to left, respecting the per-character quotas from S). These optimal sets are nested in t, and cross(t) is convex in t because its increments (mT − p_{t+1}) − t are non-decreasing. Each query therefore binary-searches the t where −D + C·Δcross(t) changes sign and evaluates the cost D·(|S| − t) + C·cross(t) there. O((|S| + |T|) + Q log) total.

Validation: both official samples reproduce exactly (14, and 1940586297), and 300 randomised tiny cases (|S|, |T| ≤ 4 over a 2-letter alphabet, costs 0–5) match a Dijkstra search over the actual operation sequences. Nothing was submitted to the judge; solutions are written and tested locally only.
