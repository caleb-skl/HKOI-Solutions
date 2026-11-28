import sys
from collections import deque

def main():
    data = list(map(int, sys.stdin.read().split()))
    if not data:
        return
    n = data[0]
    start = tuple(data[1:1 + n])

    def is_goal(state):
        return all(p == state[0] for p in state)

    if is_goal(start):
        return
    parent = {start: None}
    dq = deque([start])
    goal = None
    while dq and goal is None:
        state = dq.popleft()
        for d in range(n):
            p = state[d]
            blocked_from = any(state[e] == p for e in range(d))
            if blocked_from:
                continue
            for q in (p - 1, p + 1):
                if q < 0 or q > 2:
                    continue
                if any(state[e] == q for e in range(d)):
                    continue
                ns = list(state)
                ns[d] = q
                ns = tuple(ns)
                if ns not in parent:
                    parent[ns] = (state, (p, q))
                    if is_goal(ns):
                        goal = ns
                        break
                    dq.append(ns)
            if goal is not None:
                break
    moves = []
    st = goal
    while parent[st] is not None:
        prev, mv = parent[st]
        moves.append(mv)
        st = prev
    moves.reverse()
    sys.stdout.write("\n".join(f"{a} {b}" for a, b in moves))

main()
