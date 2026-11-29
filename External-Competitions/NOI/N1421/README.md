# N1421 - 動物園 (Zoo)

Source: HKOI Judge — NOI 2014 (External Competitions / NOI). Time limit 1.000 s; memory limit 256 MB.

## Problem

For a string S and each prefix S[1..i], let num[i] be the number of strings that are both a prefix and a suffix of that prefix and do not overlap themselves (length at most i/2). Output, for each of up to 5 strings (length up to 10^6), the product Π (num[i] + 1) modulo 1,000,000,007.

## Sample

Strings `aaaaa`, `ab`, `abcababc` → `36`, `1`, `32`. (For `aaaaa`, num = 0, 1, 1, 2, 2.)

## Answer

See `solution.py`: with the KMP prefix function π, the borders of prefix i are its π-chain. Let cnt[x] count the borders of x; the longest border of i not exceeding i/2 is found by binary lifting on the π tree, and num[i] = cnt[half] + 1 (or 0). Verified on the sample and against direct border enumeration on random strings.

---
Statement summary based on the HKOI Judge task page. Copyright China Computer Federation.
