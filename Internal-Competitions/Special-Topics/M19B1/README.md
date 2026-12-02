# M19B1 Blokus Duo / Testing

Source: Internal Competitions / Special Topics — M19B1 Blokus Duo / Testing (HKOI Training Camp 2019 AI Competition). Strategy-submission task, C++ only, 55.000 s / 8192 MB as printed on the page.

## Problem — from the page and its downloads

The judge page itself carries almost no rules: it says this task tests your strategy against three benchmark strategies (Random — the `random.cpp` in the download — plus two stronger ones, Alpha and Beta, whose sources are not provided), with fixed seeds across submissions, and gives the cut-off times (Seeding stage Day 2 4pm; Elimination stage Day 3 10am). Everything else is in the page's two downloads, which this archive used: the introduction slides (PDF) and the source/utilities zip (game library, controller, `human` and `random` strategies, a `pairs` executor and HTML viewer tools).

From those files: standard Blokus Duo on a 14×14 board, 21 polyomino pieces per player, Purple first. The first piece must cover your start square — (4, 4) for Purple, (9, 9) for Orange; later pieces must touch your own colour diagonally and never edge-to-edge (the library's `IsMoveLegal` is the authority). No passing while a move exists. **The score is simply the number of board squares of your colour** (`game_util::GetScore` counts cells; there are no endgame bonuses in this implementation). A submission is a C++ file defining, in namespace `PLAYER`, a concrete `game::Player` with `initialize(player_number, shared_ptr<Game>, seed)` and `move(valid_moves)`, plus `PLAYER::get()`; limits per the slides: 500 KB source, 25 s per player per game.

## Answer

`solution.cpp` is a greedy one-ply strategy in that exact format. For every legal move it applies the move on a board copy and scores:

    10 · (piece size) + 1.0 · (my anchor corners) − 1.6 · (opponent anchor corners) + 2.0 · (opponent corners covered)

where an *anchor corner* is an empty cell diagonally adjacent to a colour but not edge-adjacent to it — the cells from which future pieces can grow. When at most 60 candidate moves remain, the corner proxies are replaced by exact mobility counts from the library's own `GetValidMoves` (0.35 · my mobility − 0.55 · opponent mobility added). A tiny seeded random jitter breaks ties.

Validated locally with the downloaded framework (compiled with its own `compile.cpp`, played through its `pairs` executor): **20 wins in 20 games against the benchmark Random strategy** (10 pairs, both colours; typical scores ~78–24 out of 89 squares), at roughly 0.05 s per game — far inside the 25 s limit. Alpha and Beta are not in the download, so performance against them cannot be verified from the published materials; the strategy is a solid greedy baseline, not a proven winner against them.

File: `solution.cpp` (C++11, in the framework's strategy format; build with the zip's `compile.cpp` as `strategies/<name>.cpp`).
