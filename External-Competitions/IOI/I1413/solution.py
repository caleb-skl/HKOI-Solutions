# IOI 2014 "Game" (HKOI version) — grader task.
# Implement initialize(N) and hasEdge(u, v) -> 0/1.
#
# Winning strategy for Jian-Jia: maintain the connected components
# ("groups") of the YES answers so far. A question inside one group is
# answered NO (the group is already connected by YES flights, so a NO
# changes nothing Mei-Yu can conclude). A question between groups A
# and B is answered NO unless every other pair between A and B has
# already been answered NO — in that case answer YES and merge the
# groups (a NO would prove the network disconnected). With this rule
# Mei-Yu can never determine whether the network is connected before
# the very last question: a fully-NO cut can never be completed early
# (its last pair would have been answered YES), and the YES spanning
# tree can only be completed on the last question overall (when a
# group is formed, all pairs inside it have already been asked).

_state = {}

def initialize(N):
    _state.clear()
    _state["n"] = N
    _state["parent"] = list(range(N))
    _state["size"] = [1] * N
    _state["no"] = {}  # (rootA, rootB) with rootA < rootB -> NO count

def _find(x):
    parent = _state["parent"]
    while parent[x] != x:
        parent[x] = parent[parent[x]]
        x = parent[x]
    return x

def hasEdge(u, v):
    parent = _state["parent"]
    size = _state["size"]
    no = _state["no"]
    ru, rv = _find(u), _find(v)
    if ru == rv:
        return 0
    a, b = (ru, rv) if ru < rv else (rv, ru)
    cnt = no.get((a, b), 0)
    if cnt == size[ru] * size[rv] - 1:
        # forced YES: merge the two groups, merging NO-count maps
        # union by size
        if size[ru] < size[rv]:
            ru, rv = rv, ru
        # ru absorbs rv
        parent[rv] = ru
        size[ru] += size[rv]
        newno = {}
        for (x, y), c in no.items():
            if x == a and y == b:
                continue
            nx = ru if x in (a, b) else x
            ny = ru if y in (a, b) else y
            if nx == ny:
                continue
            key = (nx, ny) if nx < ny else (ny, nx)
            newno[key] = newno.get(key, 0) + c
        _state["no"] = newno
        return 1
    no[(a, b)] = cnt + 1
    return 0
