# J223 Ice Cream

Source: HKOI judge, Local Competitions — HKOI Junior (judge.hkoi.org/task/J223). (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

David holds S₁ 1-dollar, S₂ 2-dollar and S₅ 5-dollar coins (each up to 10⁸) and buys one scoop at shop A (price X_A) and one at shop B (price X_B), in either order. At a shop he hands over any subset of his current coins totalling at least the price; any overpayment z is returned as change by the shops' fixed greedy algorithm (as many 5-coins as possible, then 2-coins, then 1-coins), and the change joins his holdings for the second shop. Minimise the number of shops he receives change from, and output a construction attaining the minimum (or "Impossible").

## Answer

The total value is conserved (an overpayment returns in full as change), so buying both is possible iff S₁ + 2S₂ + 5S₅ ≥ X_A + X_B, by handing over everything twice. An exact payment from given holdings is decided in O(1): try the maximum usable number of 5-coins and one fewer — with more 5-coins the 1-coins needed for the remainder only shrink (large-remainder regime), and in the small-remainder regime only the parity of the remainder matters. For 0 change shops, the solution searches the number of 5-coins in A's exact payment (extremal candidates first, then a full scan); for a fixed count, A paying with as many 2-coins as possible never harms B's exact payment, by an exchange argument on B's feasibility condition. For 1 change shop there are two shapes: the first shop pays exactly and the second is handed all remaining coins, or the first shop overpays by a small amount z ∈ {1, …, 9} (or hands over everything), genuinely converting denominations through the change, and the second shop pays exactly from the resulting holdings. For 2 change shops, handing over everything at both shops works whenever the cheaper cases fail.

Validation: all three samples produce valid optimal plans, and 460 random small and medium cases agree with a brute force that enumerates every payment sequence — this caught a real bug in the first version, where the change for an overpayment z was miscomputed as z mod 2 one-dollar coins instead of (z mod 5) mod 2, which had spuriously "created" value on overpayments of 5. Nothing was submitted to the judge; solutions are written and tested locally only.
