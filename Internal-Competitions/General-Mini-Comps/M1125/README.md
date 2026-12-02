# M1125 Jump Across the River

Source: [HKOI Online Judge — M1125](https://judge.hkoi.org/task/M1125) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB.

## Problem

Positions 0..N lie across a river; position i has a rock iff the i-th character of the given string is '#' (positions 0 and N are guaranteed rocks). Dr Jones starts at position 0 and must reach position N, jumping forwards or backwards by exactly his current jumping interval and always landing on a rock. Choosing the initial interval is free; changing the interval costs 1 energy, whatever the size of the change. Output the minimum total energy needed. (1 ≤ N ≤ 100,000; 1 ≤ K ≤ 10.)

The statement never defines the input value K. The sample forces its meaning: K is the maximum permitted interval, 1 ≤ interval ≤ K. Without that cap the sample below would need 0 energy (set the interval to 5 and jump straight across), not 1.

Sample: `5 2` / `##.#.#` → `1` — interval 1 for 0→1, then pay 1 to change to interval 2 for 1→3→5.

## Answer

[solution.cpp](solution.cpp). A 0-1 BFS over states (position, current interval): jumping to a rock at distance exactly the current interval costs 0, switching to any other interval at the current position costs 1; all intervals start at distance 0 at position 0. The answer is the best distance over intervals at position N. If N is unreachable the statement says nothing; this solution outputs −1. Validated against a Dijkstra reference on 200 random instances (0 mismatches); the sample reproduces.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
