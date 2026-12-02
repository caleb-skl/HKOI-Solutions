# M1514 Snow White's Shuffling

Source: [HKOI Online Judge — M1514](https://judge.hkoi.org/task/M1514) · Standard I/O.

## Problem

A deck of cards, initially empty, is processed through M commands (M, K ≤ 10^6; K is fixed for the whole input): type 1 places a card with number x on top of the deck; type 2 takes the K-th card from the top and places it on top; type 3 asks for the number on the y-th card from the top (guaranteed to exist). Output the answer to each type-3 command. (The statement says the commands occupy "the following N lines" — N is undefined; M lines are meant, as the sample confirms.)

## Answer

[solution.cpp](solution.cpp). An implicit treap keyed by position from the top supports all three operations in O(log n): push = merge a new node in front; type 2 = split off the first K−1 cards and the K-th card, then merge as (K-th, first K−1, rest); type 3 = order-statistics walk.

Validated against a naive list simulation on 200 random command sequences (0 mismatches). Sample outputs: 2, 1.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
