# 01701 — LRU Cache

Source: https://judge.hkoi.org/task/01701 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

You are to implement a LRU (Least Recently Used) cache with a capacity C. A cache has the following operations:
- GET key: Return the value associated with the key, or -1 if the key does not exist in the cache. Also, the key will become the most recently-used key.
- SET key value: Insert the key with the given value into the cache. If the key already exists, update its value. If the cache is full, delete the least recently-used key first before insertion.

## Input

The first line contains two integers C and Q, the capacity of the cache and the number of operations respectively. Each of the following Q lines contains an operation as described above.

## Output

For each GET operation, output its result on a separate line.

## Samples

Sample 1 input:
```
4 13
SET 1 1
SET 2 2
SET 3 7
SET 4 4
GET 1
GET 4
GET 2
GET 5
SET 8 5
SET 9 3
GET 3
GET 8
GET 1
```
Sample 1 output:
```
1
4
2
-1
-1
5
-1
```

## Constraints

1 ≤ C ≤ 10^5; 1 ≤ Q ≤ 10^6; 1 ≤ key, value ≤ 10^9.

## Notes

The page does not say explicitly whether SET on an existing key also makes it the most recently used key; the archived program follows standard LRU behaviour (it does), and likewise eviction happens only when inserting a new key into a full cache. In the sample, SET 8 evicts key 3 and SET 9 evicts key 1.

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
