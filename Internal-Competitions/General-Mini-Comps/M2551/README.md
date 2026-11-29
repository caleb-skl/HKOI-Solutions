# M2551 Tree Programming

Source: [HKOI Online Judge — M2551](https://judge.hkoi.org/task/M2551) · Time limit: 1.000 s · Memory limit: 256 MB · C++20 only (function task; file tree.cpp, header tree.h, template zip provided)

## Problem

A tree has N nodes labelled 0..N−1; node i starts with colour A_i ∈ {0, 1}. For S iterations, every node's colour is updated simultaneously by a function you write,

```cpp
int update(int my_colour, std::vector<int> neighbour_colours);
```

called once per node per iteration with the node's current colour and the sorted list of its neighbours' current colours; the returned colour must lie in [0, 10^9]. Afterwards another function you write,

```cpp
int answer(int my_colour);
```

is called once per node to produce the node's final answer. The statement defines the intended computation only through its worked example (below): after the iterations, each node's answer must be the number of its neighbours that were black (colour 1) initially.

Worked example (tree 0—1, 1—2, 1—3, 3—4; A = 1, 0, 0, 1, 0; S = 2). First iteration: update(1, {0}) = 2, update(0, {0, 1, 1}) = 4, update(0, {0}) = 2, update(1, {0, 0}) = 2, update(0, {1}) = 3, giving colours 2, 4, 2, 2, 3. Second iteration leaves every colour unchanged (e.g. update(4, {2, 2, 2}) = 4). Then answer(2) = 0, answer(4) = 2, answer(2) = 0, answer(2) = 0, answer(3) = 1 — indeed each node's count of initially black neighbours.

Note on the sample test (N = 5, S = 0, same tree and A; printed output "Correct / Output: 0 2 0 0 1"): with S = 0, update is never called and answer sees only the node's own initial colour; nodes 0 and 3 share initial colour 1 but have different expected answers (0 and 1), so no implementation of answer alone can produce that output. The sample is therefore read as illustrating the target values; the archived functions implement the computation for S ≥ 1, as in the worked example.

## Sample grader

Input: N S; then N−1 edge lines; then the A line. Output: "Correct" followed by the reported answers, or "Wrong Answer" followed by the reported and actual answers. Compile command printed on the page: `g++ -O2 -std=c++17 -o tree grader/tree.cpp`.

## Constraints

N ≤ 100; 0 ≤ S ≤ 10^9; A_i ∈ {0, 1}. Subtasks: (1) 7 pts, N ≤ 5, S ≤ 3; (2) 14 pts, N ≤ 10, S ≤ 100; (3) 27 pts, S = 1; (4) 19 pts, N ≤ 10; (5) 33 pts, no additional constraints.

## Answer

[solution.cpp](solution.cpp) — update encodes the count in the colour itself: while the colour is still an initial colour (0 or 1), return 2 + #{neighbours with colour 1}; once the colour is at least 2 it is final and is returned unchanged, so any number of further iterations (S up to 10^9) is harmless. answer returns colour − 2 (and 0 for an untouched initial colour, the S = 0 case discussed above). A `#ifdef LOCAL_TEST` mock grader reproduces the sample format; the worked example (S = 1, 2 and 7) yields 0 2 0 0 1.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test cases) is available under a Creative Commons Attribution-ShareAlike 4.0 International licence.*
