# M17A2 Different Languages

Source: Internal Competitions / Brain Teasers — M17A2 Different Languages (2017 April Fool's Contest, author cmli). 1 s / 256 MB.

## Problem — as printed, and as deduced

The entire statement is one line stitched from six languages: "Please 輸出 άθροισμα Из 鮮明 liczby" — *please* (English), 輸出 "output" (Chinese), **άθροισμα "sum"** (Greek), Из "from" (Russian), 鮮明 (Chinese/Japanese, a decoy adjective), liczby "of numbers" (Polish). Read together: "Please output the sum of the numbers." Input: N (1 ≤ N ≤ 100), then N integers between −100 and 100. Output: one integer, "the answer of the problem". The only sample is N = 1, [1] → 1, which fits the sum reading (and inevitably several others).

## Answer

The filed program outputs the sum of the N integers — the only operation the statement's one content word (άθροισμα) names.

File: `solution.cpp` (C++17).
