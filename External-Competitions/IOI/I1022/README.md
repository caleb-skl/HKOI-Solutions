# I1022 - Traffic Congestion

Source: HKOI Judge — IOI 2010 "Traffic Congestion" (External Competitions / IOI). Time limit 2.000 s; memory limit 1 GB.

## Problem

N cities (numbered 0 to N-1) are joined by roads forming a tree. An arena will be built in one city; every city's people then travel along the unique path to the arena. The congestion of a choice is the maximum, over all roads, of the number of people travelling along that road. Output the minimum possible congestion over the choice of arena city.

Worked example on the page (populations: city 0: 10, city 1: 10, city 2: 10, city 3: 20, city 4: 20; roads 0-2, 1-2, 2-3, 3-4): building the arena in city 2 gives congestion 40 (20 people from city 4 and 20 from city 3 cross road 2-3); building it in city 3 gives 30 (10 + 10 + 10 cross road 2-3); the answer is 30.

## Input — and a warning about its format

The first line gives N (2 <= N <= 100,000). Then follow N-1 lines S_i D_i P_i, one per road (the page's prose says "the next N lines", but a tree has N-1 roads and all samples give N-1 lines).

The population values P_i need care. The prose says P_i is "the number of people that live in city S_i", but the page's own worked example refutes that: city 2 must have 10 people (the flow 30 = 10 + 10 + 10 into city 3, and the diagram labels city 2 with 10), while the only line with S_i = 2 carries P_i = 20. The reading that fits the worked example and samples 1, 2 and 4 is the first-appearance rule: each city takes the P_i of the first line in which it appears, as either endpoint. Under it, sample 1 gives populations (10, 10, 10, 20, 20) — city 2 from the line "0 2 10" — sample 2 gives (10, 10, 20, 30, 40), and sample 4 gives both cities 1,000,000, matching all three printed outputs (30, 40, 1000000). The archived program implements this rule.

Sample 3 as printed (a star: lines "0 2 100", "0 1 100", "0 3 100", "0 4 100", output 400) is irreconcilable under every reading: all populations are 100 under any assignment, and building the arena in the centre city then gives congestion 100 (each road carries one leaf's 100 people), so the minimum cannot exceed 100, let alone be 400. The archived program outputs 100 for that input. (The page's subtask 1 also misprints its line condition as "S_i = 1 and D_i = i+1" where a straight line of cities is meant.)

## Output

One integer: the minimum possible traffic congestion.

## Answer

See `solution.py`. With populations assigned by the first-appearance rule, it roots the tree and computes every directed side sum by rerooting: for arena city a the congestion is the largest side sum over a's incident roads, and the answer is the minimum over a. Verified on samples 1, 2 and 4 and against brute force on random trees generated under the first-appearance data model.

---
Statement summary based on the HKOI Judge task page. Copyright IOI 2010 organizer. Task used under fair use as a license was not specified.
