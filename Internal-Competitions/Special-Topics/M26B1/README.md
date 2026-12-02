# M26B1 Coins

Source: [HKOI Online Judge — M26B1](https://judge.hkoi.org/task/M26B1) · Function task · Time limit 1.000 s · Memory limit 256 MB · Special Topics (statement credited to the IOI 2020 organiser, CC BY 4.0).

## Problem

64 coins are numbered 0–63, each showing heads (0) or tails (1); coin c is cursed. Implement `coin_flips(b, c)`, returning at most k coin indices to flip, and `find_coin(b)`, which receives the array after the flips and must return c. Subtasks vary k from 64 down to 1.

Sample: with c = 63 and all coins heads, flipping only coin 63 works.

## Answer

[solution.cpp](solution.cpp). Let s(b) be the XOR of the indices of the tails coins; since indices are below 64, s(b) < 64. Flipping coin j changes s by XOR with j, so `coin_flips` flips the single coin j = s(b) ⊕ c, making the post-flip XOR exactly c, and `find_coin` recomputes the XOR. One flip always suffices (when s(b) = c it flips coin 0, which leaves the XOR unchanged), so every subtask including k = 1 is covered. (The story's "random reported tails coin" is not an input to either procedure.) Verified with a mock grader built to the sample-grader protocol on the sample and 200 random cases.

---
*Statement summarised from the task page. Copyright IOI 2020 organiser / Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution 4.0 International licence.*
