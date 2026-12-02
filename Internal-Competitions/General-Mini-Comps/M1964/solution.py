#!/usr/bin/env python3
"""M1964 Injection -- simulator under a literal reading of the statement.

The statement's conflict mechanics are ambiguous in places and its
printed samples 3-7 are internally impossible (M > N, b_i not distinct);
see README.md.  This program implements the following concrete reading:

- Token starting at b_i has type i; the destination of type t is b_{f(t)}.
- Each second, every token not at its destination moves one edge along
  the (unique) tree path towards its destination; tokens at their
  destination stay.
- Conflicts: tokens are grouped by target node (a staying token targets
  its own node).  A head-on swap (two tokens targeting each other's
  node) is also a conflict, as Sample 1 requires.  In each conflict
  exactly one token wins and proceeds; the others stay where they are
  and are injected: their type t becomes f(t) (using the type at the
  moment of change).
- The winner is the token whose current node is farthest from the root;
  on a tie, a token moving up beats one moving down or staying; if
  still tied, either may win -- the answer is the minimum total time
  over those choices, found by BFS over states (small inputs) or a
  greedy choice (large inputs).

This reading reproduces Samples 1 and 2.  Two simplifications are
worth noting: a token that loses a head-on swap stays in place while
the winner moves into its node, so the per-token destination check is
what ends the process (Sample 1's fast branch relies on exactly this);
and conflicts are resolved per target group / swap pair, without a
global treatment of long move chains.
"""
import sys
from collections import deque

sys.setrecursionlimit(1000000)


def solve() -> None:
    data = list(map(int, sys.stdin.read().split()))
    if not data:
        return
    it = iter(data)
    N = next(it); M = next(it)
    parent = [0] * (N + 1)
    children = [[] for _ in range(N + 1)]
    for v in range(2, N + 1):
        p = next(it)
        parent[v] = p
        children[p].append(v)
    b = [0] + [next(it) for _ in range(M)]          # b[i] = node numbered i
    f = [0] + [next(it) for _ in range(M)]          # f[i] = f(i)

    depth = [0] * (N + 1)
    order = [1]
    for v in order:
        for c in children[v]:
            depth[c] = depth[v] + 1
            order.append(c)
    # binary lifting for next-step queries
    LOG = max(1, N.bit_length())
    up = [[0] * (N + 1) for _ in range(LOG)]
    up[0] = parent[:]
    up[0][1] = 1
    for k in range(1, LOG):
        for v in range(1, N + 1):
            up[k][v] = up[k - 1][up[k - 1][v]]
    tin = [0] * (N + 1); tout = [0] * (N + 1)
    timer = 0
    stack = [(1, 0)]
    while stack:
        v, idx = stack[-1]
        if idx == 0:
            timer += 1; tin[v] = timer
        if idx < len(children[v]):
            c = children[v][idx]
            stack[-1] = (v, idx + 1)
            stack.append((c, 0))
        else:
            tout[v] = timer
            stack.pop()

    def is_anc(u, v):
        return tin[u] <= tin[v] <= tout[u]

    def next_step(u, v):
        if u == v:
            return u
        if is_anc(u, v):
            # child of u on the path to v: lift v up to just below u
            diff = depth[v] - depth[u] - 1
            node = v
            bit = 0
            while diff:
                if diff & 1:
                    node = up[bit][node]
                diff >>= 1; bit += 1
            return node
        return parent[u] if u != 1 else u

    dest_of_type = [0] * (M + 1)
    for t in range(1, M + 1):
        dest_of_type[t] = b[f[t]]

    # state: tuple over tokens 0..M-1 of (node, type); token i starts at b_{i+1} with type i+1
    start = tuple((b[i + 1], i + 1) for i in range(M))

    def is_done(state):
        return all(node == dest_of_type[typ] for node, typ in state)

    def step_options(state):
        """All possible next states after one second (branching on free ties)."""
        nodes = [nd for nd, _ in state]
        types = [tp for _, tp in state]
        targets = []
        for i in range(M):
            d = dest_of_type[types[i]]
            targets.append(nodes[i] if nodes[i] == d else next_step(nodes[i], d))
        # conflict groups: by target
        groups = {}
        for i in range(M):
            groups.setdefault(targets[i], []).append(i)
        # crossings not already sharing a target group
        in_group_conflict = set()
        for g in groups.values():
            if len(g) > 1:
                in_group_conflict.update(g)
        crossings = []
        pos_of_node = {}
        for i in range(M):
            pos_of_node[nodes[i]] = i
        for i in range(M):
            j = pos_of_node.get(targets[i])
            if j is not None and j != i and targets[j] == nodes[i] and nodes[i] != nodes[j]:
                if i < j and i not in in_group_conflict and j not in in_group_conflict:
                    crossings.append((i, j))
        conflict_sets = [g for g in groups.values() if len(g) > 1] + [list(c) for c in crossings]

        def winner_options(members):
            def key(i):
                moving_up = targets[i] == parent[nodes[i]] and targets[i] != nodes[i]
                return (depth[nodes[i]], 1 if moving_up else 0)
            best = max(key(i) for i in members)
            return [i for i in members if key(i) == best]

        # branch over winner choices per conflict set
        choices = [[]]
        for members in conflict_sets:
            opts = winner_options(members)
            choices = [c + [(set(members), w)] for c in choices for w in opts]
        results = []
        for choice in choices:
            winner_of = {}
            losers = set()
            for members, w in choice:
                winner_of[frozenset(members)] = w
                for i in members:
                    if i != w:
                        losers.add(i)
            new_state = []
            for i in range(M):
                if i in losers:
                    new_state.append((nodes[i], f[types[i]]))  # injected: type -> f(type)
                else:
                    new_state.append((targets[i], types[i]))
            results.append(tuple(new_state))
        return results

    if is_done(start):
        print(0)
        return
    if M <= 9:
        # BFS over states for the exact minimum
        seen = {start}
        dq = deque([(start, 0)])
        while dq:
            state, t = dq.popleft()
            for ns in step_options(state):
                if is_done(ns):
                    print(t + 1)
                    return
                if ns not in seen:
                    seen.add(ns)
                    dq.append((ns, t + 1))
        print(-1)
        return
    # large inputs: deterministic greedy (first winner option)
    state = start
    t = 0
    seen = {start}
    while t < 10_000_000:
        ns = step_options(state)[0]
        t += 1
        if is_done(ns):
            print(t)
            return
        if ns in seen:  # loop under greedy choices; give up
            print(t)
            return
        seen.add(ns)
        state = ns
    print(t)


if __name__ == "__main__":
    solve()
