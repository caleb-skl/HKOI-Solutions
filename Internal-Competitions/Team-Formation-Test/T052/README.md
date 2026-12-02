# T052 Protest

Source: HKOI judge, Team Formation Test (judge.hkoi.org/task/T052). (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

N ≤ 1000 distinct slogans of seven lowercase letters must all appear as lines of a document. The first slogan is already present via INPUT (cost 7, its length). A new line is made by COPY-AND-PASTE of any existing line (cost 1) followed by at most one TRANSFORM of that line (cost = Hamming distance to the copied content). No extra lines are allowed. Minimise the total cost. Time limit 1 s, memory 256 MB.

Samples: (protest, protect, project) → 11; (dynamic, program, cangive, correct, answers) → 35.

## Answer

Every line's content is always one of the slogans, and following each slogan's derivation (the content it was copied as) gives a spanning arborescence rooted at the first slogan: content-creation times strictly decrease along derivation edges, so there are no cycles, and copying a line before it is transformed is captured by the same model. The total cost is therefore 7 + (N − 1)·1 + (sum of Hamming distances over the tree edges), minimised by the minimum spanning tree of the complete graph with Hamming distances (Prim's algorithm, O(N²)).

Validation: both samples reproduce, and the formula matches a breadth-first search over the exact editor state (line contents and transformed flags, including transforming the first line and copying lines before they are transformed) on 60 randomised tiny instances. Nothing was submitted to the judge; solutions are written and tested locally only.
