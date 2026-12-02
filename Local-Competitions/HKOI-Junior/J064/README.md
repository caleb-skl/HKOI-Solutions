# J064 Cave Adventures

Source: HKOI judge, Local Competitions — HKOI Junior (judge.hkoi.org/task/J064). (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

Weapon k covers a set of monster levels; by the statement's rule it always covers level k itself and only levels below k. Buy a set of weapons covering every level 1…N with no level covered twice, or print −1.

## Answer

The choice is forced from the top: level N can only be covered by weapon N. Inductively, once the levels above ℓ are settled, every untaken weapon above ℓ has its own level already covered, so its set overlaps the covered levels and it is ineligible; the only candidate for a still-uncovered level ℓ is weapon ℓ itself. Take it if its set is disjoint from the covered levels, otherwise the answer is −1. (Should an input ever violate the label property, the code falls back to a general exact-cover search, Algorithm X with minimum-column branching.)

Validation: the sample reproduces (weapons 3 and 4), and 80 random instances — half obeying the label property, half arbitrary — agree with brute-force subset enumeration, checking both the verdict and the printed partition. Nothing was submitted to the judge; solutions are written and tested locally only.
