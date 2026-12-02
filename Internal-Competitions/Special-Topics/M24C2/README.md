# M24C2 Magic Cards

Source: Internal Competitions / Special Topics — M24C2 Magic Cards (IOI 2022). Two-step function task, C++20 only, 1.000 s / 256 MB.

## Problem

Cards are numbered `1..N`. In each of `Q` plays the assistant is shown `K` distinct cards, must discard exactly one, and returns the other `K−1` cards in a chosen order. In a second run the magician is shown the returned tuples in random order and must name each discarded card. Implement `init_assistant(int N, int K)`, `choose_cards(int[] cards)` (returns the `K−1` kept cards in order), `init_magician(int N, int K)` and `find_discarded_card(int[] cards)`. Constraints: `2 ≤ K ≤ 8`, `K ≤ N ≤ 10000`, `1 ≤ Q ≤ 50000`. (A strategy exists only when `K! ≥ N − K + 1`: there are `P(N, K−1)` possible tuples and `C(N, K)` sets, and each tuple can serve only one set.) Subtasks: `K = 2, N ≤ 3`; `K = 3, N ≤ 5`; `K = 6, N ≤ 12`; `K = 8`.

Note on the statement: the printed sample output's second line is truncated on the task page (it ends after `discarded_card = ` on every load). The worked example in the text says: from `[1, 3, 4]` discard 3 and leave `[1, 4]`; from `[1, 2, 3]` discard 1 and leave `[3, 2]`. Those are one valid pair of plays, not the only ones — this solution's plays differ but are equally valid (e.g. from `[1, 3, 4]` it also discards 3, showing `[4, 1]`).

## Answer

Cards are handled 0-based internally (`solution.cpp`). Both sides compute the same strategy at init:

**Mode MIN** (used whenever `N ≤ 2·(K−1)!`, which covers the `K = 8, N ≤ 10000` subtask since `2·7! = 10080`; proven exact there). Let `F = (K−1)!`, `S'` the shown set, and `rank` the lexicographic rank of the shown order among all orderings of `S'`. The magician answers `d = (min(S') + 1 + rank) mod N`. The assistant, given `S` with `m = min(S)`: if some `d ≠ m` in `S` lies at cyclic distance `≤ F` from `m`, discard such a `d` and show `S∖{d}` in the ordering of rank `dist(m, d) − 1` (the anchor `min(S') = m` is unchanged). Otherwise discard `m` itself: every other card is then at distance `> F` from `m`, which for `N ≤ 2F` forces `dist(min(S∖{m}), m) ≤ F` (if `a' = min(S∖{m}) > m`, `dist(a', m) = N − (a' − m) ≤ N − F − 1 ≤ F − 1`; if `a' < m`, `dist(a', m) = m − a' ≤ N − F − 1`), so the ordering of rank `dist − 1` with anchor `min(S')` decodes correctly.

**Mode MATCH** (small decks outside the MIN range, e.g. `K = 3, N ∈ {5, 6, 7, 8}`): both sides run the same deterministic Hopcroft–Karp matching between `K`-sets and ordered `(K−1)`-tuples at init (a tuple is adjacent to the `K`-sets containing its set). The assistant shows the tuple matched to its set; the magician inverts the matching. Coverage is verified at build time; any uncovered set falls back to Mode MIN.

Simpler schemes do **not** work: anchoring on the first shown card confines the rank to a block of size `(K−2)!` and fails on ~0.7% of random sets even for `(10000, 8)`, and plain sum-plus-rank decodings fail on clustered sets; both were tested and rejected before settling on the two modes above.

Verified locally with a two-run mock grader implementing the page's protocol (assistant run, shuffled magician run, `Accepted: chosen_cards = [...]; discarded_card = ...` lines): exhaustive plays for `(N, K) = (3, 2)`, `(5, 3)`, `(7, 3)`, `(8, 3)` and all 924 sets of `(12, 6)`, plus 5000 random plays of `(10000, 8)` — all accepted.

File: `solution.cpp` (C++20; provides the four required functions, no `main`).
