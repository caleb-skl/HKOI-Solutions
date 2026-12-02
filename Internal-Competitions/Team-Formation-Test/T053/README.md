# T053 Shuffle

Source: HKOI judge, Team Formation Test (judge.hkoi.org/task/T053). (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

A shuffling machine always rearranges a deck of N ≤ 30,000 cards in the same way. The input gives the outcome a₁, …, a_N of shuffling the deck (1, 2, …, N) once. Output the number of shuffles required to return to the original arrangement (the answer is guaranteed smaller than 2³¹). Time limit 2 s, memory 256 MB.

Sample: N = 6, a = (4, 1, 5, 2, 6, 3) → 3.

Note: an earlier research pass for this task fabricated an entirely different, formula-based statement (a shuffle defined by an index formula in a parameter K, with N ≤ 10⁹); that variant does not exist on the page. The statement above is the screenshot-verified one.

## Answer

One shuffle maps an arrangement (x₁, …, x_N) to (x_{a₁}, …, x_{a_N}), so the number of shuffles to return is the order of the permutation i → a_i: the least common multiple of its cycle lengths. The sample's cycles are (1 4 2) and (3 5 6), giving lcm(3, 3) = 3.

Validation: the sample reproduces, and 200 random permutations (N ≤ 60) match direct iteration of the shuffle. Nothing was submitted to the judge; solutions are written and tested locally only.
