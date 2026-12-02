# J161 Model Answer

Source: HKOI judge, Local Competitions — HKOI Junior (judge.hkoi.org/task/J161). (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

Alice, Bob and Carlos each answer N multiple-choice questions (choices A, B, C). Design a model answer (or report impossibility) such that Alice scores at least P while Bob and Carlos each score at most P − 1. N ≤ 10⁵.

## Answer

Start from the baseline key equal to Alice's answers: she scores N, and Bob (resp. Carlos) matches her exactly on the all-equal positions and the positions where his answers agree with hers against the third person. Any valid key differs from this baseline in at most N − P positions, and flipping a position away from Alice's letter has a type-dependent effect: flipping an all-equal position reduces both rivals by 1; flipping an agree-with-Bob position to the unused third letter reduces Bob by 1 (and symmetrically for Carlos); flipping it to Carlos's letter reduces Bob but raises Carlos, which is usable only against Carlos's slack. The greedy spends flips in that order — all-equal first, then third-letter flips, then cross flips — which is optimal because each phase's flips dominate the later ones; the constructed key is verified against the three score conditions before being printed.

Validation: both samples reproduce (the first matches the sample's key), and 300 random small cases agree with brute-force enumeration of all 3^N keys — feasibility in every case, and every emitted key re-checked against the score conditions. Nothing was submitted to the judge; solutions are written and tested locally only.
