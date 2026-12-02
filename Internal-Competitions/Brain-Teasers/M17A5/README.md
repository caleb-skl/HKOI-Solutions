# M17A5 Hidden Message

Source: Internal Competitions / Brain Teasers — M17A5 Hidden Message (2017 April Fool's Contest, author cmli). 1 s / 256 MB.

## Problem — as printed, and as deduced

The only prose sentence is meaningless on its face: "Ok, use this prove us that the hyper electricity for its reserved section threatened on decreasing dose narrowed usage monitoring because electron released." Its 23 word-initials spell the hidden instruction: **OUTPUT THE FIRST ODD NUMBER**. Input: N (1 ≤ N ≤ 100), then N positive integers ≤ 101. Output: the answer if there is one, otherwise the printed fallback "Goodest English". Samples: [1 2 3 4 5] → 1; [3 4 3 4 3 4] → 3; [2] → Goodest English.

## Answer

Output the first odd number in the list, or "Goodest English" if there is none. Verified on all three samples.

File: `solution.cpp` (C++17).
