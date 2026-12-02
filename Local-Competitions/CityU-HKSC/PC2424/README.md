# PC2424 Boss Battle

Source: CityU-HKSC group, PC2424. (The problem statement is © CityU Hong Kong Secondary School Coding Challenge. Hosted with permission.)
Problem page: https://judge.hkoi.org/task/PC2424 — standard I/O. Limits: 1 s, 256 MB.

## Problem

$N$ heroes have HP $A_i$; HP $< 0$ is dead (forever — heals skip the dead), HP $= 0$ is near-dead. Up to $2 \times 10^5$ events: range attack (each hero in range with a shield consumes one shield and takes no damage — as the sample's NOTE table confirms — others lose $x$ HP), range heal (living heroes gain $x$), shield one hero (stacking), and range queries counting dead or near-dead heroes.

Sample: the six query answers are $2, 2, 1, 2, 3, 4$, matching a step-by-step simulation.

## Answer

Square-root decomposition. Per block: a lazy HP add (living heroes only), a lazy shield decrement, and the living heroes' base HPs kept sorted so that after a full-block damage the newly dead are popped from the low end (each hero dies once). A full-block attack takes a shortcut when the block's minimum living shield is at least 1 (all shields drop by one, lazily) or its maximum living shield is 0 (pure damage); otherwise the block is pushed and processed hero by hero — such a pass consumes at least one shield in the block, and since total shields are bounded by the number of shield events, the total hero-by-hero work over full blocks is $O(\text{block size} \times \text{total shields})$. Partial blocks are pushed, processed directly and rebuilt; near-dead counts in full blocks are binary searches over the sorted HPs.

Verification: the sample (including every row of the NOTE table) reproduces; 40 random small event sequences match a naive simulation.
