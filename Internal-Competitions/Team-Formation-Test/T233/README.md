# T233 The World Tour

Source: HKOI judge, Team Formation Test (judge.hkoi.org/task/T233). C++17 function task; template/grader zip `tour.zip`.

## Problem

Implement `bool tour_possible(int N, int M, int[] U, int[] V, int P1, int C1, int P2, int C2)`. A directed graph has N ≤ 10⁵ vertices and M ≤ 2×10⁵ edges (no self-loops, no parallel edges). Decide whether there is a walk that starts at vertex 0, ends at vertex N−1, and visits vertex P1 exactly C1 times and vertex P2 exactly C2 times, where every occurrence of the vertex in the walk's vertex sequence counts (including the start/end if they coincide with P1/P2). P1 ≠ P2; 0 ≤ C1 ≤ C2 ≤ 10⁹. Samples: (N=2, 0↔1, P1=0 C1=3, P2=1 C2=5) → No; (6-vertex example, P1=0 C1=1, P2=3 C2=3) → Yes.

## Answer

**Blocks.** Once a walk leaves a strongly connected component it never returns, so all visits to P1 form one contiguous block inside SCC(P1), and likewise for P2. Inside a nontrivial SCC, a vertex v can be visited exactly k times for every k ≥ 1 between an entry point and an exit point: enter on a simple path to v, loop k−1 times on a simple cycle through v, leave on a simple path. Count 1 needs no cycle; count ≥ 2 needs v on a directed cycle (a nontrivial SCC, since there are no self-loops).

**A zero count.** If Ci = 0 the walk must avoid Pi entirely, so the whole question is decided in G′ = G ∖ Pi: for the other vertex Pj with Cj ≥ 1, feasible iff 0 reaches Pj in G′ and Pj reaches N−1 in G′, plus Pj lies on a cycle of G′ when Cj ≥ 2. (This automatically rejects Pj cases poisoned by Pi being 0 or N−1, and cycles through Pj that pass through the other special's SCC are fine — only stepping on Pi is forbidden.) If C1 = C2 = 0 it is plain reachability from 0 to N−1 in G ∖ {P1, P2}.

**Different SCCs, both counts positive.** The two blocks appear in one of two orders. Order "P1 first" is feasible iff (i) some path from 0 to P1 avoids every vertex of SCC(P2) — entering SCC(P2) early would consume P2's only block before P1 is visited, (ii) P1 reaches P2, (iii) P2 reaches N−1, and (iv) each count is 1 or its vertex is cyclic. Order "P2 first" is symmetric. Concatenating simple paths and in-SCC cycles realises the counts exactly, and the middle/final paths cannot re-enter the other SCC (that would merge the components).

**Same SCC (joint case).** Compress the inside-SCC part of the walk to its sequence of special visits (C1 ones and C2 twos). Between consecutive special visits the walk follows a path whose interior avoids both specials. Hops 1→2 and 2→1 always exist (a simple path inside the SCC). A hop i→i exists iff Pi lies on a directed cycle avoiding Pj ("hop11"/"hop22"). The first special visit can be σ iff 0 reaches Pσ in G ∖ Pτ, and the last can be σ iff Pσ reaches N−1 in G ∖ Pτ (call these F1, F2, L1, L2; at least one of F1/F2 and one of L1/L2 holds iff 0 reaches the SCC and the SCC reaches N−1, by a shortest-path argument). Entry hop, visit sequence and exit hop are independent, so feasibility is a property of the sequence:

- hop11 and hop22: every sequence works, except when one type is visited exactly once and that single visit is forced to be simultaneously the first and the last special visit (e.g. C1 = 1 with F = L = {P1} and C2 ≥ 1 is impossible; C1 = C2 = 1 needs (F1 ∧ L2) ∨ (F2 ∧ L1)).
- hop11 only: no two consecutive P2-visits, so the C2 visits sit in the C1 + 1 gaps around the P1-visits (leading, C1 − 1 internal, trailing), at most one per gap. A forced first/last symbol fills or bans the corresponding end gap: feasible iff C2 ≥ (number of forced-filled end gaps) and C2 ≤ (C1 + 1) − (number of forced-empty end gaps). hop22 only is symmetric.
- Neither hop: the sequence must strictly alternate, so |C1 − C2| ≤ 1, with C1 = C2 + 1 requiring F1 ∧ L1, C2 = C1 + 1 requiring F2 ∧ L2, and C1 = C2 requiring (F1 ∧ L2) ∨ (F2 ∧ L1).

All tests are reachability/SCC computations: one Kosaraju pass plus a constant number of BFS/DFS sweeps, O(N + M) time and memory overall. "Pi on a cycle avoiding Pj" is tested by reverse BFS from Pi in G ∖ Pj plus a check of Pi's out-neighbours.

Verified: both zip samples (No, Yes) through the sample grader; 885,940 randomised brute-force comparisons (BFS over (vertex, count1, count2) with exact counts 0..6) over random digraphs, strongly connected digraphs, bottleneck graphs of two cycles sharing a vertex, and chains with back edges, N ≤ 7, all (P1, P2) pairs including endpoints — 0 mismatches. A max-size random instance (N = 10⁵, M = 2×10⁵) runs in ~0.3 s including I/O.
