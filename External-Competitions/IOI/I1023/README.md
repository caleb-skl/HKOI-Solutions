# I1023 - Maze

Source: HKOI Judge — IOI 2010 "Maze" (External Competitions / IOI). Output-only task.

## Problem

A cornfield is a rectangular grid of squares: `#` is standing corn, `X` is an obstacle that cannot be crushed. A maze is made by crushing some corn squares into path squares (`.`). The crushed squares must form a tree (connected, no cycles); exactly one crushed square lies on the perimeter of the field — the entrance; the core is the crushed square farthest from the entrance along the path, and it must lie in the interior. The submission is a zip containing maze1.txt ... maze10.txt, one for each input file field1.txt ... field10.txt in the zip linked from the task page (the field data is external to this repository). The total score is the sum over the 10 cases, each capped at 11 points: if P is the entrance-to-core path length, case 1 scores 10^(P/20), cases 2-4 score 10^(P/4000), case 5 scores 10^(P/5000), case 6 scores 10^(P/54), case 7 scores 10^(P/33), case 8 scores 10^(P/95), case 9 scores 10^(P/104) and case 10 scores 10^(P/7800). The page's illustration: for its 6x10 example field, its example maze has P = 12 and scores 10^(12/20) ≈ 3.98 points on case 1.

## Answer

See `solution.py`: `make_maze(field)` grows a single long path of crushed squares from a perimeter entrance — each new square must touch the existing path only at its head, so the crushed squares always induce a simple path (hence a valid tree) with exactly one perimeter square and an interior far end — preferring moves with the fewest onward options (Warnsdorff's heuristic), with randomised restarts keeping the longest path found. On the page's example field it produces a valid maze with P = 17, better than the page's own illustrated P = 12. Validity (tree property, single perimeter entrance, interior core) was verified on the example field and on random fields up to 200x200. Run directly, the script converts field<n>.txt files to maze<n>.txt.

---
Statement summary based on the HKOI Judge task page. Copyright IOI organizer. Task used under fair use as a license was not specified.
