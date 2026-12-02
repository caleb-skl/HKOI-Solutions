# M1838 Hit the Bubbles!

Source: [HKOI Online Judge — M1838](https://judge.hkoi.org/task/M1838) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB · ICPC Mode (Teams).

## Problem

N ≤ 50000 bubbles bounce at speed 1 on horizontal segments [l_i, r_i] at distinct heights y_i, with scores v_i (possibly negative). A turret at an integer x ∈ [L, R] fires a ball with velocity (dx, 1), dx ∈ {−1, 0, 1}. You choose x and every bubble's starting position and direction; output the maximum total score and a witness configuration.

Samples: two bubbles worth 10 and 20 both hittable → 30 with a full witness; a 3-bubble sample where the −10 bubble is dodged → 5.

## Answer

[solution.cpp](solution.cpp). Bubble i can only be met at time y_i, when the ball is at X_i = x + dx·y_i; by choosing the phase of its triangle-wave motion it can be placed at any point of its segment at that time, and can also avoid any single point. So bubble i is hittable iff X_i ∈ [l_i, r_i] and avoidable always, and each positive bubble contributes iff x lies in the interval [l_i − dx·y_i, r_i − dx·y_i] — a max-weight interval stabbing problem solved by a sweep line. The witness is built from the unfolded phase φ = l_i + (target − l_i) − y_i, which also yields the required endpoint directions. Verified on both samples (score and full witness simulation) and 150 random small instances against brute force over all x plus witness simulation.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
