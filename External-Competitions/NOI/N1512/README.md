# N1512 - 軟件包管理器 (Software Package Manager)

Source: HKOI Judge — NOI 2015 (External Competitions / NOI). Time limit 1.000 s; memory limit 512 MB.

## Problem

Packages 0…n−1 form a dependency tree rooted at 0: package i ≥ 1 depends on exactly one package d_i < i. Operations: `install x` installs x and every not-yet-installed ancestor of x; `uninstall x` removes x and every installed package in x's subtree. After each operation output how many packages changed state. n, q up to 100,000.

## Samples

For n=7, dependencies `0 0 0 1 1 5` and operations install 5, install 6, uninstall 1, install 4, uninstall 0, the outputs are `3 1 3 2 3`. A second sample (n=10) gives `1 3 2 1 3 1 1 1 0 1`.

## Answer

See `solution.py`: an Euler tour flattens subtrees to intervals; installed Euler positions are kept in a sorted set with a Fenwick tree for subtree counts, so install walks only through newly installed ancestors and uninstall visits exactly the nodes it clears. Verified on both samples and against brute force on random small trees.

---
Statement summary based on the HKOI Judge task page. Copyright China Computer Federation.
