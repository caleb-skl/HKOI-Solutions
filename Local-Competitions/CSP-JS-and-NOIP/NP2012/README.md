# NP2012 — 動物園 (Zoo)

Source: CSP-J/S & NOIP, Local Competitions (https://judge.hkoi.org/task/NP2012). Time limit 1.000 s, memory 256 MB. File I/O: read from zoo.in, write to zoo.out. (The problem statement is © China Computer Federation.)

## Problem

Animals are k-bit numbers (k ≤ 64); the zoo keeps n of them. Each rule (p, q) says an animal with bit p set needs feed q. The feed list is everything the kept animals need. Count how many of the animals not kept could be added without changing the feed list (n, m ≤ 10⁶).

## Answer

`solution.cpp` (C++17). A feed is bought iff some rule on a bit that is set in at least one kept animal names it — the OR of all kept animals gives the active bits, and the bought set is collected and sorted. A bit position is *dangerous* if any rule on it names a feed that is not bought. An animal is addable iff it has no dangerous bit set, so with D dangerous positions among the k bits, exactly 2^(k−D) animals are addable; all n kept animals are among them, giving 2^(k−D) − n. The count is computed in `unsigned __int128` since it can reach 2⁶⁴.

Note on the samples: as printed in the judge's sample blocks, the first sample reads `3 4 3 5 / 1 4 6 / 0 3 / 2 4 / 2 5` (output 13 = 2⁴ − 3, all rules' feeds bought) and the second `2 3 2 4 / 1 2 / 1 3 / 2 4` (output 2: bit 2 is dangerous since feed 4 is not bought, leaving the addable unkept animals 0 and 3).

## Verification

Both samples reproduce under the readings above. Checked against brute-force enumeration on 400 random small cases (k ≤ 6) — 0 mismatches.
