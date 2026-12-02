# NP1902 — 公交換乘 (Bus Transfer)

Source: CSP-J/S & NOIP (Local Competitions), via the HKOI Online Judge (https://judge.hkoi.org/task/NP1902). Time limit 1.000 s, memory limit 256 MB. (The problem statement is © 2019 HKOI.)

## Problem

A chronological list of `n ≤ 10⁵` rides is given, each with a type, a price (`≤ 1000`) and a time `t_i` (nondecreasing). A subway ride (type 0) always costs its price and issues a voucher worth that price. A bus ride (type 1) is free if a usable voucher exists, and otherwise costs its price. A voucher can be used at most once, only within 45 minutes of the subway ride that issued it (`t_bus − t_sub ≤ 45`), and only when its value is at least the bus fare. When several vouchers are usable, the earliest issued one is consumed. Output the total fare. (The statement's rule 1 mentions a subway fare "fixed at 10 yuan"; that is its example wording — the given `price_i` governs, as both samples confirm.)

Input is read from `transfer.in`: `n`, then `n` lines `type_i price_i t_i`. Output goes to `transfer.out`.

### Samples

Input:

```
6
0 10 3
1 5 46
0 12 50
1 3 96
0 5 110
1 6 135
```

Output: `36`. (The bus at t=46 rides free on the 10-yuan voucher; the bus at t=96 finds the 12-yuan voucher expired — 46 minutes old; the last bus cannot use the 5-yuan voucher for a 6-yuan fare.)

Input:

```
6
0 5 1
0 20 16
0 7 23
1 18 31
1 4 38
1 7 68
```

Output: `32`. (All three buses ride free: the 18-yuan bus must skip the too-small 5-yuan voucher and takes the 20-yuan one; the 4-yuan bus takes the earliest qualifying voucher, the 5-yuan one; the 7-yuan bus at t=68 uses the 7-yuan voucher issued at t=23, exactly 45 minutes earlier.)

## Answer

`solution.cpp` (C++17, file I/O via `freopen` on `transfer.in` / `transfer.out`). The process is a deterministic simulation, not an optimisation. Vouchers are kept in per-price FIFO queues; since issue order and time order coincide, each queue's front is that price's earliest unused voucher, with expired fronts dropped lazily. A bus ride scans prices from its fare up to 1000 and consumes the smallest-id front (the earliest issued usable voucher).

## Verification

Both samples reproduce (36; 32). Checked against a direct list-scanning simulation on 300 random ride lists — 0 mismatches. A maximum-size stress case (`n = 10⁵`) runs in about 0.17 s on the archive machine.
