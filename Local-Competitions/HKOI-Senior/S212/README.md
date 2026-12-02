# S212 — Super Chat

Source: HKOI Senior, Local Competitions (https://judge.hkoi.org/task/S212). Time limit 1.000 s, memory 256 MB. (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

Each Super Chat's price sets a pin duration (0 s below $25 — never pinned — up to 18,000 s at $2500). At any moment the 3 newest currently-pinned chats are displayed; a chat pushed out can reappear when newer chats expire. Chats keep counting down after the stream ends. Given N ≤ 200,000 chats at distinct increasing purchase times, output each chat's total visible seconds.

## Answer

`solution.cpp` (C++20). Chat i is invisible exactly when at least 3 later-purchased chats are pinned simultaneously, so its visible time is dur_i minus the measure of {t ∈ [T_i, T_i + dur_i) covered by ≥ 3 later pin intervals}. Process chats in decreasing purchase time, maintaining a lazy segment tree over compressed time coordinates that stores, per segment, the total length with coverage count 0, 1, 2, ≥ 3 by the already-inserted (later) intervals. Query chat i's interval for the ≥ 3 length, then insert its interval. O(N log N).

## Verification

All 3 judge samples reproduced exactly (including sample 2's 3001, where chat 1 reappears after chat 3 expires, and sample 3's easily missed 1600–1880 visibility window of chat 2). 300 random instances match an independent event-sweep brute force.
