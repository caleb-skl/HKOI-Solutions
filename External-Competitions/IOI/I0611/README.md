# I0611 - Deciphering the Mayan Writing

Source: HKOI Judge — IOI 2006 "Deciphering the Mayan Writing" (External Competitions / IOI). Time limit 1.000 s; memory limit 32 MB.

## Problem

Given a word W of g glyphs and a text S (glyphs are a–z and A–Z, case-sensitive), count the substrings of S of length g that are permutations of W.

Input: g and |S| (1 ≤ g ≤ |S| ≤ 3,000,000), then W, then S. Output: the count.

## Sample

Input:

```
4 11
cAda
AbrAcadAbRa
```

Output: `2` (the windows "Acad" and "cadA").

## Answer

See `solution.py`: sliding window over the 52 glyph counts, tracking how many counts currently equal W's, in O(|S|) time. Verified on the sample.

---
Statement summary based on the HKOI Judge task page. Copyright IOI 2006 organizer. Task used under fair use as a license was not specified.
