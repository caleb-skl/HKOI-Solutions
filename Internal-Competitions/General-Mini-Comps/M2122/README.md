# M2122 Tournament of Elementalists

Source: [HKOI Online Judge — M2122](https://judge.hkoi.org/task/M2122) · Standard I/O task (no language restriction). Time limit 1.000 s, memory 256 MB.

## Problem

There are three types of elementalists in a rock-paper-scissors cycle: Ocean beats Inferno, Inferno beats Woodland, and Woodland beats Ocean. If two elementalists of the same type battle, either of them can win. A total of 2^N elementalists — C_Ocean of type Ocean, C_Inferno of type Inferno and C_Woodland of type Woodland — play a single-elimination tournament. The initial bracket can be arranged arbitrarily. Given a favourite type T, determine whether some elementalist of type T can be the overall winner.

Input: N; then C_Ocean, C_Inferno, C_Woodland; then the string T (one of `Ocean`, `Inferno`, `Woodland`). Output `Yes` or `No`.

Constraints: 1 ≤ N ≤ 20 and C_Ocean + C_Inferno + C_Woodland = 2^N. (The task page has been seen with two different subtask tables — one of them states the total as "N", a flattening of 2^N in the page's maths markup, and allows N up to 10^5; the statement, samples and the version above are the same in both. The solution below is O(1) and uses 64-bit counts, so it is unaffected by which table is live.)

## Sample

Input:
```
3
2 4 2
Ocean
```
Output:
```
Yes
```

Input:
```
3
7 1 0
Inferno
```
Output:
```
No
```

Input:
```
3
2 3 3
Ocean
```
Output:
```
Yes
```

## Answer

[solution.cpp](solution.cpp) — Rename the types relative to the favourite: let t be the number of elementalists of type T, u the number of the type that T beats, and v the number of the type that beats T. Then

**T can win the tournament if and only if t ≥ 1 and u ≥ N − ⌊log₂ t⌋.**

Equivalently u + ⌊log₂ t⌋ ≥ N: a block of 2^j elementalists of type T can fill a sub-bracket of size 2^j and emerge as a single T that has effectively already survived j rounds, and each U can shield the champion's path in one further round, so the t favourites "cover" ⌊log₂ t⌋ of the N rounds by themselves and the remaining rounds must be covered by U's.

Why the criterion is exact. The key step is a lemma about sub-brackets: **a bracket can produce a winner whose type is not V if and only if it contains a U or contains no V.** Indeed, if it contains a V but no U, then every sub-bracket of it that contains a V is won by a V (V beats or ties everything present), so the winner is V; the converse — that one U always suffices to keep the winner away from V — follows from the criterion itself applied cyclically to T and U together with a counting argument (if both failed, the two failure inequalities b ≤ k − ⌊log₂ a⌋ − 1 and c ≤ k − ⌊log₂ b⌋ − 1 would sum against a + b + c = 2^k to a contradiction). Now split a bracket of size 2^(k+1) into two halves: T wins the whole bracket if and only if T wins one half while the other half can produce a non-V winner. Applying the lemma to the non-champion half and the criterion (inductively) to the champion half, the split can be chosen exactly when u ≥ (k+1) − ⌊log₂ t⌋: put min(t, 2^k) favourites and just enough U's into the champion half, and the U-count hypothesis leaves at least one U in the other half whenever that half still contains a V. The anchors are immediate: t = 0 is hopeless, v = 0 always works (then u = 2^N − t ≥ N − ⌊log₂ t⌋), and u = 0 with v > 0 fails, since no V can ever be eliminated.

Testing: the criterion was derived against an exact oracle — a memoised DP computing, for every count triple, the set of types that can win a bracket with those counts by trying all splits into halves. The formula agrees with the oracle on **every** triple (t, u, v) for all bracket sizes 2^1 through 2^6 (2,925 triples), on 861 + 1,298 boundary-focused triples (u within ±2 of the threshold N − ⌊log₂ t⌋) at sizes 2^7 and 2^8, and the lemma above was checked on all 783 triples of sizes up to 2^5. The compiled program was additionally run end-to-end against the oracle for all count triples and all three choices of favourite type at sizes up to 2^5 plus boundary triples at 2^6 (2,907 runs, no mismatch), and the three samples reproduce exactly.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
