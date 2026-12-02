# T232 Challenge of Hanoi

Source: HKOI judge, Team Formation Test (judge.hkoi.org/task/T232). C++17 function task; template/grader zip `hanoi.zip`. Time limit 2 s, memory 768 MB.

## Problem

Implement `void init(int N)`, `int execute(int l)` and `void update(int l, int r)`. The recursion Hanoi(N, X, Z, Y) generates M = 2^N − 1 commands (1 ≤ N ≤ 18); command i is a rod pair (from, to) and moves whichever disk is currently on top of the `from` rod. All disks start on rod X and the configuration persists across calls. Initially every command is visible.

- `update(l, r)` toggles the visibility of commands l..r; invisible commands are skipped.
- `execute(l)` applies the visible commands from position l onward, in order. A command is invalid if its source rod is empty or its top disk is larger than the destination rod's top disk. Execution stops just before the first invalid command (which is not applied; the ones before it are), and returns that command's position, or 0 if every remaining visible command was applied.

Up to Q = 10^5 operations in total. Sample (N = 3; execute 2, update 5 6, execute 4, update 2 5, execute 3) → 3, 7, 0.

## Answer

Represent a configuration as three 18-bit masks, one per rod: bit d of mask[r] is set iff disk d (0 = smallest) is on rod r. The top of a rod is its lowest set bit, so a command is checked and applied with a couple of bit operations (invalid iff the source mask is 0, or the destination's lowest set bit is smaller than the source's). The whole configuration packs into 54 bits of a uint64_t.

A naive `execute` costs O(M) — up to 2.6 × 10^5 commands — which is too slow when repeated 10^5 times. Instead, split the command array into blocks of 512 and memoise each block as a function on configurations: for every entry configuration actually seen, store the exit configuration and the first invalid position inside the block (0 if the block runs cleanly; commands before an invalid one are applied, so the exit configuration is the state at the stop point). `execute` simulates its first, partial block directly, then walks whole blocks, taking memo hits in O(1) and simulating (and recording) only blocks whose entry configuration is new. `update` flips visibility with a per-block lazy tag (only the two partial blocks are materialised) and clears the memos of every block it touches. Each block's memo is capped at 4096 entries and cleared on overflow, bounding memory.

The state space actually visited is small in practice — configurations recur constantly across executes — so memo hits dominate. Measured at N = 18, Q = 10^5 on this machine: mixed random executes/updates 123 ms; executes only 5 ms; 10^5 rounds of (small update + execute(1)) 95 ms. A fully adversarial sequence engineered to never revisit a block entry configuration could still degrade towards the naive bound; no such pattern arises from the operation mix tested, and subtasks 1 (N ≤ 10, Q ≤ 3000) and 2 (≤ 10 executes) are trivially covered even by the naive simulation.

Verified: the zip sample (3, 7, 0), and a differential test against a naive simulator — 400 random trials (N = 1..13), 234,193 operations of which 117,087 were executes: every return value and the full disk configuration after every operation matched.
