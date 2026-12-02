# T2621 Chained Together

Source: HKOI judge, Team Formation Test (judge.hkoi.org/task/T2621). C++20 function task; template/grader zip `chained.zip`.

## Problem

Implement `void init(int N, vector<int> U, vector<int> V, int M, vector<int> A, int K)` and `long long minimum_instructions(int X)`. M students stand on the nodes of a tree (edges U[i]–V[i]); student j starts at A[j]. At all times, consecutive students j and j+1 must be within distance K of each other. One instruction moves one student to a neighbouring node (the distance condition must hold after every instruction). `minimum_instructions(X)` is one mission: student 0 must end at node X, positions persist between missions, and the number of instructions must be minimised. The statement guarantees that the optimal final positions are unique.

Constraints of the archived variant (the one in the downloaded zip, whose samples and grader format match): 1 ≤ K < N ≤ 2×10⁵, 2 ≤ M ≤ 2×10⁵, Q ≤ 4×10⁵ missions; the grader's first line is "N M K". Samples: path 0-1-2-3-4, M=3, A=[2,1,0], K=1: X=4 → 6, then X=0 → 6 (the chain shuffles step by step to (4,3,2), cost = Σ dist(final, initial) = 6). Sample 2: edges 0-1, 0-2, 3-1, 4-1, A=[3,4,0], K=2: X=2 → 4, then X=3 → 3.

**Variant note.** The judge page rotates statements for this group. Another variant seen on 2026-11-30 has a different grader format (N alone on the first line), a different sample (A=[0,1,2,3], K=1 → 3/2/1) and 6 subtasks instead of 8. The zip variant above is the one archived; the algorithm below is variant-independent.

## Answer

The minimum number of instructions for a mission equals min over valid final configurations F with F₀ = X of Σⱼ dist(Aⱼ, Fⱼ), and that minimum is attained by the **greedy projection**, processed in student order: F₀ = X, and each Fⱼ is the point of the ball B(Fⱼ₋₁, K) closest to Aⱼ — namely Aⱼ itself if dist(Aⱼ, Fⱼ₋₁) ≤ K, otherwise the node at distance dist(Aⱼ, Fⱼ₋₁) − K from Aⱼ on the path Aⱼ → Fⱼ₋₁ (the closest point of a tree ball to an outside point lies on that path). The resulting F is the unique optimal final configuration, and Σⱼ dist(Aⱼ, Fⱼ) instructions suffice: the students can be shuffled into place one step at a time without ever breaking the distance condition (verified exhaustively against BFS over joint configurations, see below).

Implementation: binary lifting (LCA, distances, and "node at distance d from u towards v") gives each projection in O(log N). The per-mission scan stops at the first student who does not move: the current configuration is valid, so that student is already within K of its unchanged predecessor, and inductively every later student stays too. So a mission costs O((1 + number of students who move) · log N); a full cascade of all M students at N = M = 2×10⁵ takes ≈ 0.05 s locally, but an adversarial sequence that drags a packed chain back and forth makes every mission a full cascade, i.e. Θ(Q · M log N) worst case — no lazy shortcut for the cascade is implemented.

Verified: both zip samples through the sample grader (6, 6 and 4, 3); 4,500 random small instances (13,500 missions: N ≤ 8, M ≤ 4, sequences of 3 missions with persistent positions) where the greedy cost, the BFS minimum over joint configurations, and the enumerated minimum of Σ dist all agree, and the optimal final configuration is always unique and equal to the greedy one; plus 300 random grader inputs run end-to-end against the BFS answers.
