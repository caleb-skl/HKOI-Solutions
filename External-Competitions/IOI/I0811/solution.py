# IOI 2008 "Type Printer".
# Build the trie of the words. Any printing order corresponds
# to a walk on the trie: typing a letter descends an edge,
# "-" ascends, "P" prints the word at the current node. Every
# edge must be descended at least once; an edge is ascended
# unless it lies on the path to the word printed last. So the
# minimum is N prints + 2*(edges) - (deepest word depth), and
# it is achieved by a depth-first walk that always explores
# the branch of a deepest word last.

import sys
sys.setrecursionlimit(1000000)

def solve():
    lines = sys.stdin.read().splitlines()
    if not lines:
        return
    n = int(lines[0])
    words = [lines[1 + i].strip() for i in range(n)]
    children = [{}]
    is_word = [False]
    depth = [0]
    for w in words:
        node = 0
        for ch in w:
            nxt = children[node].get(ch)
            if nxt is None:
                nxt = len(children)
                children[node][ch] = nxt
                children.append({})
                is_word.append(False)
                depth.append(depth[node] + 1)
            node = nxt
        is_word[node] = True
    # deepest word node
    target = max((i for i in range(len(children)) if is_word[i]),
                 key=lambda i: depth[i])
    on_path = [False] * len(children)
    # mark path to target: rebuild via parents
    parent = [-1] * len(children)
    for i in range(len(children)):
        for ch, j in children[i].items():
            parent[j] = i
    x = target
    while x != -1:
        on_path[x] = True
        x = parent[x]
    ops = []
    def dfs(u):
        if is_word[u]:
            ops.append("P")
        kids = sorted(children[u].items(),
                      key=lambda kv: on_path[kv[1]])
        for ch, v in kids:
            ops.append(ch)
            dfs(v)
            if not on_path[v]:
                ops.append("-")
    dfs(0)
    out = [str(len(ops))] + ops
    sys.stdout.write("\n".join(out) + "\n")

solve()
