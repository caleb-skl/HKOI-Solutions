# I0021 - Walls

Source: HKOI Judge — IOI 2000 "Walls" (External Competitions / IOI). Time limit 2.000 s; memory limit 256 MB.

## Problem

Towns (numbered 1 to N) are joined by non-crossing great walls, each connecting exactly two towns, at most one wall per pair of towns, the whole network connected. The walls divide the country into M regions (the last region listed is the outside region). The input gives, for each region, the towns on its border in the order of a clockwise trip along the border (counterclockwise for the outside region). L club members live in distinct towns. The members want to meet in a single region; a member travelling to the meeting region does not enter any town and crosses as few walls as possible. The crossing-sum of a region is the total, over all members, of the number of walls each must cross to reach it. Output the minimum crossing-sum over all regions.

Input: M (2 ≤ M ≤ 200), N (3 ≤ N ≤ 250), L (1 ≤ L ≤ 30), the L member towns, then for each region a count I and the I border towns. Output: one integer.

## Sample

For the page's sample (10 regions, 10 towns, members in towns 3, 6, 9) the output is `2`: meeting in the region bordered by towns 2, 4, 7, 3, the member from town 3 crosses 0 walls, the member from town 6 crosses the wall between towns 4 and 7, and the member from town 9 crosses the wall between towns 2 and 4.

## Answer

See `solution.py`: each wall is a border segment shared by the regions listing it, so build the dual graph (regions as nodes, walls as edges). A member in town t starts, at 0 crossings, in every region whose border contains t; crossing one wall moves to an adjacent region. BFS per member gives crossing numbers to all regions; summing over members and taking the minimum gives the answer. Verified on the sample and the single-member case (0).

Note: an earlier garbled extraction of this page suggested a wall-building/separation task; the rendered page is unambiguous that the walls already exist and the task is the meeting-region minimisation above.

---
Statement summary based on the HKOI Judge task page. Copyright IOI organizer. Task used under fair use as a license was not specified.
