# T212 Food Kangaroo

Source: HKOI judge, Team Formation Test (judge.hkoi.org/task/T212). Standard stdin/stdout task. (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

N cities (≤ 2·10^5) are joined by free highways and by HT ≤ 500 toll highways (toll ≤ 10^9). D ≤ 2·10^5 delivery orders each ask to carry a box from X_k to Y_k for a reward R_k; each order can be taken infinitely often, but at most one box can be carried at a time. Starting at city 1 with an unrestricted (possibly negative) balance, decide whether the profit is unbounded (print YES), and if not, print NO and the maximum achievable profit.

Samples: a 6-city instance → `NO / 1`; the same instance with three orders → `YES`; a 7-city instance → `NO / 2`. (The page's second sample intentionally shows a wrong profit to illustrate the 30% first-line partial score.)

## Answer

Contract the free highways into components. Only components incident to a toll highway, plus city 1's component, can matter — at most 1001 "core" components, since HT ≤ 500; an order touching any other component is unreachable (its endpoints are guaranteed connected, so it lies inside one peripheral component). An order whose endpoints lie in one reachable component repeats for free and immediately gives YES. Every other usable order becomes a single arc X→Y with weight R_k − dist(X, Y), where dist is the shortest toll distance between the components (Dijkstra from each core component over the ≤ 500 toll edges): carrying the box along a shortest route is always optimal, since no second box can be picked up meanwhile. Keeping the toll edges themselves as arcs of weight −toll for the empty legs, a walk's profit is the sum of its arc weights, so unbounded profit is exactly a positive cycle reachable from city 1's component, and otherwise the optimum is the longest path — both read off one Bellman-Ford run from the start component (|V| rounds; a relaxation in the last round means YES). The answer is max(0, best distance).

Validation: all three distinct official samples reproduce exactly. The solver was compared against an independent brute-force oracle — Bellman-Ford on the uncontracted (city × carried-order) state graph with forced delivery on arrival — on 1,500 randomised small instances (N ≤ 6, up to 3 orders): zero mismatches in both the YES/NO verdict and the maximum profit. (A first version weighted order arcs by R_k alone, effectively teleporting the delivery leg; it wrongly answered YES on sample 1 and was caught by the samples before the oracle runs.) Nothing was submitted to the judge; solutions are written and tested locally only.
