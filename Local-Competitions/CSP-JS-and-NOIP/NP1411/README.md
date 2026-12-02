# NP1411 生活大爆炸版石頭剪刀布 (Rock–Paper–Scissors–Lizard–Spock)

Source: CSP-JS-and-NOIP group, NP1411. (The problem statement is © China Computer Federation.)
Problem page: https://judge.hkoi.org/task/NP1411 — file I/O: `rps.in` / `rps.out`. Limits: 1 s, 128 MB.

## Problem

A and B play $N \le 200$ rounds of the five-gesture game （剪刀 scissors 0, 石頭 rock 1, 布 paper 2, 蜥蜴人 lizard 3, 斯波克 Spock 4). Each repeats a fixed cycle (lengths $N_A, N_B \le 200$). A win scores 1, a loss or draw 0. Output A's and B's total scores. The win relation is the standard one: scissors beats paper and lizard; rock beats scissors and lizard; paper beats rock and Spock; lizard beats paper and Spock; Spock beats rock and scissors. (The judge's Table 1 image prints only the upper triangle; the lower triangle is its antisymmetric completion, which the samples confirm.)

Samples: cycles $0\,1\,2\,3\,4$ vs $0\,3\,4\,2\,1\,0$ over 10 rounds give `6 2`; cycles $0\,1\,2\,3\,4$ vs $1\,0\,3\,2\,4$ over 9 rounds give `4 4`.

## Answer

Simulate the $N$ rounds with the two cycles indexed modulo their lengths, scoring each round from a fixed $5 \times 5$ win table.

Verification: both samples reproduce.
