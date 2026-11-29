# N1521 - 荷馬史詩 (Homer's Epic)

Source: HKOI Judge — NOI 2015 (External Competitions / NOI). Time limit 1.000 s; memory limit 512 MB.

## Problem

Word i occurs w_i times. Replace each word by a prefix-free string over a k-letter alphabet (no codeword a prefix of another), minimising the total length Σ w_i · |s_i|. Output that minimum total length, and, subject to it, the smallest possible length of the longest codeword. n up to 100,000; w_i up to 10^11 (use 64-bit integers).

## Samples

`4 2` with weights 1 1 2 2 → `12` and `2`. `6 3` with weights 1 1 3 3 9 9 → `36` and `3`.

## Answer

See `solution.py`: a k-ary Huffman code, padded with dummy zero-weight words so the tree is full. Merging in (weight, height) order — among equal weights the shallower subtree first — also minimises the longest codeword among minimum-cost codes. Verified on both samples and against an exhaustive Kraft-inequality length enumeration on random small cases.

---
Statement summary based on the HKOI Judge task page. Copyright China Computer Federation.
