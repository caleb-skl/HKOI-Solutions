# I0721 - Miners

Source: HKOI Judge — IOI 2007 "Miners" (External Competitions / IOI). Time limit 1.000 s; memory limit 16 MB.

## Problem

N shipments of food (types M, F, B), in a known order, are each sent whole to one of two mines. When a shipment arrives at a mine, the miners produce coal based on that shipment and the previous two shipments at the same mine (fewer if there have not been that many): 1 unit if all shipments considered are of one type, 2 if there are two types, 3 if there are three. Maximise the total coal from both mines.

Input: N (1 ≤ N ≤ 100,000), then the string of shipment types. Output: the maximum total.

## Samples

Input `6` / `MBMFFB` → output `12`. Input `16` / `MMBMBBBBMMMMMBMB` → output `29`.

## Answer

See `solution.py`: DP over the sequence whose state is each mine's last two shipment types (0 = none yet). Adding a type t to a mine with history (a, b) gains exactly the number of distinct types among the nonzero entries of {a, b, t}, which reproduces the 1/2/3 rule. Verified on both samples and against brute force over all distributions for short sequences.

---
Statement summary based on the HKOI Judge task page. Copyright IOI 2007 organizer. Task used under fair use as a license was not specified.
