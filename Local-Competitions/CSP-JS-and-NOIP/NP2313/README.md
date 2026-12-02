# NP2313 — 結構體 (struct)

Source: CSP-J/S & NOIP, Local Competitions (https://judge.hkoi.org/task/NP2313). Time limit 1.000 s, memory 512 MB. File I/O: read from struct.in, write to struct.out. This task only accepts C++14 on the judge. (The problem statement is © China Computer Federation.)

## Problem

Simulate C struct layout. The primitive types byte, short, int, long have size = alignment = 1, 2, 4, 8. A struct type's alignment is the maximum member alignment; its members are laid out in order, each starting at the next multiple of its own alignment, and the struct's size is rounded up to a multiple of its alignment. Process n ≤ 100 operations: (1) define a struct type, output its size and alignment; (2) define an element — elements are placed in order from address 0, each start aligned to its type — output its start address; (3) given a dotted path such as x.ba.ab, output the addressed member's start address; (4) given an address, output the dotted path of the primitive element occupying it, or ERR if it falls in padding or outside all elements. All sizes and addresses stay within 10¹⁸.

Sample: struct a { short aa; int ab; } → "8 4"; struct b { a ba; long bb; } → "16 8"; element x of type b → 0; x.ba.ab → 4; address 10 → x.bb.

## Answer

`solution.cpp` (C++17). Types are stored with size, alignment and per-member offsets computed at definition time. Elements keep their start addresses (sorted by construction). Operation 3 descends by member names accumulating offsets. Operation 4 binary-searches the element whose interval contains the address, then descends level by level, binary-searching the member with the largest offset ≤ the relative address; if the address lies beyond that member's end (padding) the answer is ERR.

## Verification

Sample reproduces exactly. 150 random operation sequences (random struct types over primitives and earlier types, elements, path queries and address queries) against an independent Python model that expands every element into a per-byte leaf map: 0 mismatches.
