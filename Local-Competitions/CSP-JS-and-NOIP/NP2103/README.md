# NP2103 — 網絡連接 (network)

Source: CSP-J/S & NOIP, Local Competitions (https://judge.hkoi.org/task/NP2103). Time limit 1.000 s, memory 512 MB. File I/O: read from network.in, write to network.out. (The problem statement is © China Computer Federation.)

## Problem

n ≤ 1000 computers act in order, each a Server or a Client with an address string. An address is valid iff it has the form a.b.c.d:e with 0 ≤ a, b, c, d ≤ 255, 0 ≤ e ≤ 65535, and no component carrying a redundant leading zero. A Server with a valid address succeeds (OK) unless an earlier Server already registered the same address (FAIL). A Client with a valid address prints the number of the Server holding that address, or FAIL if there is none. An invalid address is ignored and reported ERR.

## Answer

`solution.cpp` (C++17). Validate by splitting on the single ':' and the three '.'s, checking each component is a non-empty digit string without leading zeros and within range; keep a hash map from address to the registering server's number.

## Verification

Both samples reproduce. 200 random operation sequences (mixing valid, out-of-range, leading-zero and malformed addresses) against an independent implementation: 0 mismatches.
