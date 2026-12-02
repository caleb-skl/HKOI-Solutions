# J104 Reading Books

Source: HKOI judge, Local Competitions — HKOI Junior (judge.hkoi.org/task/J104). (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

M books, N students (the prose requires M > N), K weeks. Each week, in label order, each student returns his book and borrows the largest available book — never the one he read last week (the one he just returned). Everyone finishes any book in a week. Output the winner's total pages read.

## Answer

The key observation: the books available to a student are exactly the current shelf, because his returned book is both the only addition and the one book he may not take — so every pick is simply the shelf maximum. After week 1 the shelf holds books N+1…M in descending order b_1 ≥ … ≥ b_M, and its maximum is always the single rotating book among the top N+1; the deeper books are never picked again. The pick sequence is therefore the pure rotation b_1, b_2, …, b_{N+1}, b_1, … Student totals follow in closed form: with K = q(N+1) + r, every student gains q · S over full cycles (S = sum of the top N+1 books), plus a remainder of r consecutive books from the rotation ending at his week-1 book; the winner is q · S plus the best such window. (A direct simulation is kept as a fallback for M ≤ N, which the prose excludes but the printed constraints do not.)

Validation: both samples reproduce (14 and 235, including the per-student totals 12/14/7 and 235/195/175/165), and 150 random cases agree with a turn-by-turn simulation tracking individual book copies. Nothing was submitted to the judge; solutions are written and tested locally only.
