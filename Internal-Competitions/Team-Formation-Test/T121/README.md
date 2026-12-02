# T121 Erdős Number

Source: HKOI judge, Team Formation Test (judge.hkoi.org/task/T121). (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

There are N authors besides Paul Erdős (authors are labelled 0 to N, Erdős is 0) and M research papers; each paper lists its a_i authors (a_i ≥ 2, pairwise distinct; Σa_i ≤ 10^6, N, M ≤ 5·10^4). Erdős has number 0; anybody else's Erdős number is k + 1 where k is the lowest Erdős number of any of their co-authors (authors of a common paper). Output the numbers of authors 1..N on one line, with −1 for authors whose number is infinite. Samples: papers {0,1} and {1,2,3} → 1 2 2; a larger sample gives −1 1 4 1 −1 3 2 2.

## Answer

Breadth-first assignment over the author–paper incidence structure. Numbers are handed out in nondecreasing order from a queue seeded with Erdős. The key observation is that a paper can be "fired" the first time any of its authors receives a number d: that author is necessarily the minimum-numbered author of the paper, so every still-unnumbered author of the paper gets exactly d + 1. Each paper fires once and each author is numbered once, giving O(Σa_i) total work.

Validation: both samples reproduce, and the algorithm matches a fixpoint-relaxation brute force on 300 randomised instances (including disconnected authors and papers of size up to 5). Nothing was submitted to the judge; solutions are written and tested locally only.
