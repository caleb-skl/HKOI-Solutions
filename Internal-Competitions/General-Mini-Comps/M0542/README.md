# M0542 Append

Source: [HKOI Online Judge — M0542](https://judge.hkoi.org/task/M0542) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB.

## Problem

A string is built by n pairs (n ≤ 20,000): (0, x) appends the letter x; (p, r) with r ≤ p ≤ 5,000 appends the r letters starting p letters back from the current end. The given sequence C_w encodes w. Count the ways to write C_w as a concatenation C_u C_v with u, v non-empty and w = uv — i.e. splits of the pair sequence whose suffix is itself a valid encoding (from empty) of the corresponding suffix of w.

Sample: pairs (0,a), (1,1), (0,b), (3,3), (3,3), (3,2), (0,c) — decoding a, aa, aab, aabaab, aabaabaab, aabaabaabaa, aabaabaabaac — → `1`.

## Answer

[solution.cpp](solution.cpp). The letters never matter, only lengths. With P_j the length decoded before pair j, a split after pair k has a decodable suffix iff p_j ≤ P_j − P_{k+1} for every copy pair j > k, i.e. iff P_{k+1} ≤ min_{j>k} (P_j − p_j); a suffix-minimum sweep counts the splits in O(n). The decoded letters then match automatically, by induction: a copy inside the suffix reads positions whose counterparts in w are exactly the positions the original copy read. (The research summary's paraphrase of the copy rule — "appends the r-th letter counting back" — drops the substring length; the sample's decoding steps pin the rule down uniquely, and it is also the only reading under which the bound r ≤ p makes sense.) Verified against a letter-exact brute force on 60 random encodings; the sample reproduces.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
