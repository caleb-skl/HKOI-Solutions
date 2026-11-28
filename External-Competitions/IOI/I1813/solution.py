# IOI 2018 "Werewolf" (HKOI version) — grader task.
# Implement check_validity(N, X, Y, S, E, L, R) -> bool.
# The grader calls it exactly once per test case, so a direct
# reachability computation is fast enough: the werewolf can finish the
# trip iff some city c in [L, R] is reachable from S using only cities
# >= L (human form) and can reach E using only cities <= R (wolf form)
# — equivalently, iff the human-reachable set from S and the
# wolf-reachable set from E (in the reversed, i.e. same undirected,
# graph) share a city in [L, R].

def check_validity(N, X, Y, S, E, L, R):
    adj = [[] for _ in range(N)]
    for a, b in zip(X, Y):
        adj[a].append(b)
        adj[b].append(a)
    def reachable(start, lo, hi):
        seen = bytearray(N)
        if not (lo <= start <= hi):
            return seen
        seen[start] = 1
        stack = [start]
        while stack:
            u = stack.pop()
            for v in adj[u]:
                if not seen[v] and lo <= v <= hi:
                    seen[v] = 1
                    stack.append(v)
        return seen
    human = reachable(S, L, N - 1)   # cities >= L
    wolf = reachable(E, 0, R)       # cities <= R
    for c in range(L, R + 1):
        if human[c] and wolf[c]:
            return True
    return False
