#!/usr/bin/env python3
"""Generator for the M25C2 Tasksauthor output files.

Each tasksauthorX.out is a test input on which code A must NOT
exceed the iteration counter 1,000,000 and code B MUST exceed
it. Designs (verified against the committee's own codes):

 1/3: empty graph on 101 vertices - FloydWarshall's counter is
      exactly V^3 = 1,030,301 > 10^6, while Dijkstra/Bellman-Ford
      do almost nothing.
 2:   a path 99 -> 98 -> ... -> 0 (weight 1) plus weight-500
      direct edges from 99 and inert weight-999999 fillers, on
      100 vertices with 1050 edges: OptimizedBellmanFord needs
      all 99 iterations for each of 10 queries (99*1050*10 =
      1,039,500), FloydWarshall stays at exactly 100^3 = 10^6.
 4/6: a "skip chain": source edges 0 -> i of weight 100i+jitter
      and correction edges i -> i-1, i -> i-2, i -> i-3 with
      weights -20121, -39836, -50577. The graph is acyclic (no
      negative cycles), but ModifiedDijkstra keeps re-relaxing
      vertices as corrections arrive in decreasing order -
      about 117,849 pops per query, 1,178,490 over 10 queries.
 5:   the path trick at V = 300 with only 347 edges: Bellman-
      Ford needs 299 iterations x 347 edges x 10 queries =
      1,037,530; Dijkstra is instant on positive weights.
 7:   14 isolated vertices followed by a 100-vertex tripartite
      block with 1501 edges: RecursiveBacktracking must rule
      out X = 2, and every failed attempt is retried under all
      2^14 label choices of the isolated prefix - enough to
      pass 10^6 counter ticks, few enough for the search to
      actually exhaust and the code to report TLE itself.
 8:   K_{39,39} minus 20 edges (1501 edges): bipartite, so
      RecursiveBacktracking colours it with X = 2 immediately;
      Gamble2 TLEs by construction on any input.
"""
import random

OUT = "."  # write tasksauthorX.out next to this script when run there


def sssp(V, adj, queries):
    lines = [str(V)]
    for i in range(V):
        lines.append(" ".join([str(len(adj[i]))] +
                              [f"{j} {w}" for j, w in adj[i]]))
    lines.append(str(len(queries)))
    for s, t in queries:
        lines.append(f"{s} {t}")
    return "\n".join(lines) + "\n"


def mystery(V, edges):
    lines = [f"{V} {len(edges)}"]
    for a, b in edges:
        lines.append(f"{a} {b}")
    return "\n".join(lines) + "\n"


def write(name, text):
    with open(name, "w") as f:
        f.write(text)
    print(name, "integers:", len(text.split()))


# ---- subtasks 1 and 3: empty graph, V = 101
adj = [[] for _ in range(101)]
write("tasksauthor1.out", sssp(101, adj, [(0, 0)]))
write("tasksauthor3.out", sssp(101, adj, [(0, 0)]))

# ---- subtask 2: slow Bellman-Ford, V = 100, E = 1050
V = 100
adj = [[] for _ in range(V)]
have = set()
for i in range(1, V):
    adj[i].append((i - 1, 1))
    have.add((i, i - 1))
for i in range(0, V - 1):
    adj[V - 1].append((i, 500))
    have.add((V - 1, i))
E = sum(len(a) for a in adj)
for u in range(V):
    for v in range(V):
        if E >= 1050:
            break
        if u != v and (u, v) not in have:
            adj[u].append((v, 999999))
            have.add((u, v))
            E += 1
    if E >= 1050:
        break
write("tasksauthor2.out", sssp(V, adj, [(99, t) for t in range(10)]))

# ---- subtasks 4 and 6: skip chain, V = 91
random.seed(7)
n = 90
V = n + 1
adj = [[] for _ in range(V)]
for i in range(1, V):
    adj[0].append((i, 100 * i + random.randint(0, 50)))
for i in range(2, V):
    for s, w in ((1, -20121), (2, -39836), (3, -50577)):
        if i - s >= 1:
            adj[i].append((i - s, w))
text = sssp(V, adj, [(0, n)] * 10)
write("tasksauthor4.out", text)
write("tasksauthor6.out", text)

# ---- subtask 5: slow Bellman-Ford, V = 300, E = 347
V = 300
adj = [[] for _ in range(V)]
for i in range(1, V):
    adj[i].append((i - 1, 1))
for i in range(48):
    adj[V - 1].append((i, 500))
write("tasksauthor5.out", sssp(V, adj, [(299, t) for t in range(10)]))

# ---- subtask 7: isolated prefix + tripartite block, E = 1501
V = 114
parts = [list(range(14, 48)), list(range(48, 81)), list(range(81, 114))]
pairs = [(parts[0], parts[1]), (parts[0], parts[2]), (parts[1], parts[2])]
quota = [501, 500, 500]
edges = []
for (P, Q), q in zip(pairs, quota):
    allpairs = [(a, b) for a in P for b in Q]
    edges += allpairs[:q]
write("tasksauthor7.out", mystery(V, edges))

# ---- subtask 8: K_{39,39} minus 20 edges, E = 1501
A = list(range(39))
B = list(range(39, 78))
edges = [(a, b) for a in A for b in B]
edges = edges[:1501]
write("tasksauthor8.out", mystery(78, edges))
