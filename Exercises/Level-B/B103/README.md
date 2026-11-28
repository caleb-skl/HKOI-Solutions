# B103 — Binary Search Tree

Source: https://judge.hkoi.org/task/B103 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

A binary search tree (no duplicate keys) supports INSERT x, DELETE x and HEIGHT (print the height of the tree: the number of edges on the longest root-to-leaf path; an empty tree has height -1, a single node has height 0). Insertion is the standard BST insertion (duplicates are ignored). Deletion, as specified on the page: a leaf is removed; a node with only one child is replaced by its child; a node with two children is replaced by the smallest key in its right subtree (that successor node is then deleted). Deleting a key that does not exist does nothing.

## Input

The first line contains an integer N, the number of operations. Each of the following N lines contains one operation; x satisfies 1 ≤ x ≤ 10^9.

## Output

For each HEIGHT operation, print the answer on a separate line.

## Samples

Sample 1 input:
```
9
INSERT 5
INSERT 3
INSERT 7
HEIGHT
INSERT 1
INSERT 9
HEIGHT
DELETE 3
HEIGHT
```
Sample 1 output:
```
1
2
2
```

Sample 2 input:
```
11
INSERT 5
INSERT 3
INSERT 7
INSERT 1
INSERT 9
INSERT 8
HEIGHT
DELETE 5
HEIGHT
INSERT 6
HEIGHT
```
Sample 2 output:
```
3
2
2
```

## Constraints

1 ≤ N ≤ 10^5.

## Notes

The page adds, after the two-children rule, "If the node has no right child, replace the node with the largest key in its left subtree" — which overlaps its own one-child rule ("replace the node with its child") for a node with only a left child. The samples do not distinguish the two readings (Sample 1 deletes such a node, 3, and the height is 2 either way); the archived program follows the one-child rule as listed first. Heights are maintained incrementally along the search path, so HEIGHT is O(1). (In the worst case — sorted insertions — the tree degenerates and operations are O(N), as with any unbalanced BST.)

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
