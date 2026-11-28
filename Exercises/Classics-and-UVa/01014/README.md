# 01014 — Stamps

Source: https://judge.hkoi.org/task/01014 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Stamps are sold in denominations $50, $20, $10, $5, $2, $1, $0.5, $0.2, $0.1, in unlimited supply. For a required postage v, buy stamps worth at least v, using at most 4 stamps, with the smallest possible total value (and, among solutions with that total, as few stamps as possible). For each v, output the total value bought and the stamps used.

## Input

The input consists of one or more lines, each containing a real number v (1.0 ≤ v ≤ 200.0, with at most one decimal place); each line is a separate test case and the input ends at EOF.

## Output

For each test case, output a block: the first line is the total value of the stamps bought (e.g. `$19`, `$52`), and the following lines give, in descending denomination order, `<count> $<denomination>` for each denomination used. Blocks are separated by a blank line.

## Samples

Sample 1 input:
```
19
```
Sample 1 output:
```
$19
1 $10
1 $5
2 $2
```

Sample 2 input:
```
51.8
```
Sample 2 output:
```
$52
1 $50
1 $2
```

## Constraints

1.0 ≤ v ≤ 200.0, with at most one decimal place. At most 4 stamps; a solution always exists within these bounds (4 × $50 = $200).

## Notes

The objective order is fixed by Sample 1: for v = 19, three stamps could reach $20 (100 + 50 + 50 in tenths: $10 + $5 + $5), but the sample buys four stamps totalling exactly $19 — so the smallest total of at least v comes first (with at most 4 stamps), and the fewest stamps only breaks ties among solutions with that total (for 51.8 the smallest attainable total is $52, reached with 2, 3 or 4 stamps, and the sample uses the 2-stamp one, 50 + 2). The exact typography (`$19` with no decimals, `<count> $<value>` lines in descending denomination order) comes from the samples; amounts are printed with no decimal part when whole and one decimal otherwise, matching v's one-decimal precision. No tie-break between different compositions with the same stamp count and total is stated; the archived program's enumeration order (largest denominations first) settles such ties.

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
