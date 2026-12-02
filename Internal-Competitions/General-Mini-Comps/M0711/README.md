# M0711 Street Fighter

Source: [HKOI Online Judge — M0711](https://judge.hkoi.org/task/M0711) · Standard I/O · Time limit 1.000 s · Memory limit 64 MB.

## Problem

N special moves are defined, each by a name and a motion: a sequence of direction characters (^ v < >) followed by one attack (p or k). A log of presses follows. Whenever a move's motion occurs in the log, that move is made; print the names of the moves made, in order, one per line. If two moves can be triggered at the same time, the one whose motion first occurred is made. (1 ≤ N ≤ 50; log length ≤ 200,000; motion length ≤ 32,768.)

Sample: moves Hadoken `v>p`, Fire Hadoken `<v>p`, Shoryuken `>v>p`, Hurrican Kick `v<k`; log `<>v>pv^pkppv<k<vpv>p<v>p` → Shoryuken, Hurrican Kick, Hadoken, Fire Hadoken.

## Answer

[solution.cpp](solution.cpp). A motion contains exactly one attack character, at its end, so every occurrence ends at an attack character and no two occurrences can partially overlap — they can only nest at a shared end position. At a shared end, "first occurred" means earliest start, i.e. the longest motion ending there (the sample confirms this: at the end of `>v>p` only Shoryuken is made, not the Hadoken nested inside it). Aho–Corasick over the motions reports, for each log position, the longest motion ending there; identical motions keep the first-defined move. Verified against a naive end-position scan on 100 random instances (0 mismatches); the sample reproduces. (The statement's line numbering for the log is off by one; the sample's layout — N, then name/motion pairs, then the log — is what is implemented.)

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
