# NP2213 — 星戰 (galaxy)

Source: CSP-J/S & NOIP, Local Competitions (https://judge.hkoi.org/task/NP2213). Time limit 2.000 s, memory 256 MB. File I/O: read from galaxy.in, write to galaxy.out. This task only accepts C++14 on the judge. (The problem statement is © China Computer Federation.)

## Problem

A directed graph has n strongholds and m wormholes (n, m, q ≤ 5·10⁵, no parallel edges or self-loops). Wormholes are grouped by destination. Operations: (1) destroy one wormhole; (2) destroy a stronghold, destroying all its not-yet-destroyed incoming wormholes (outgoing ones are unaffected); (3) repair one wormhole; (4) repair a stronghold, restoring all its damaged incoming wormholes. After each operation, output YES iff every stronghold can counterattack (reach a directed cycle in the available graph, i.e. walk forever) and can shuttle continuously (has exactly one available outgoing wormhole).

## Answer

`solution.cpp` (C++17). The two conditions together are equivalent to **every vertex having exactly one available outgoing wormhole**: continuous shuttle is required directly, and if every out-degree is 1, following the unique outgoing edges must eventually repeat a vertex, giving every vertex an infinite walk for free.

Maintaining all out-degrees under vertex operations is done by randomised hashing: each vertex x gets two random 64-bit values h(x); maintain H = Σ h(x)·(available out-degree of x) over both hashes. H equals Σ h(x) for both hashes iff every out-degree is 1, with overwhelming probability. Vertex operations are O(1) with version stamps: each destination d keeps a version counter bumped by its type-2/4 operations plus the state they imposed; an edge's effective state is its own last individual state if that was stamped with d's current version, else the imposed state. Per destination, the hash sums of sources over all incoming edges (static), over currently available incoming edges, and over the current-version individually-available ones let a vertex operation adjust H by a single difference. Individual edge operations are O(1) via a hash map from (u, v) to the edge record.

## Verification

The sample (11 operations on the complete digraph on 3 vertices) reproduces exactly: NO NO YES NO YES NO NO NO YES NO NO. 60 random trials (small graphs, random operation sequences respecting the statement's guarantees) against a direct simulator tracking every edge's state and all out-degrees: 0 mismatches.
