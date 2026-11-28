import sys

def main():
    lines = sys.stdin.read().split("\n")
    if not lines or not lines[0].strip():
        return
    n = int(lines[0].split()[0])
    key = []      # node key
    left = []     # index of left child or -1
    right = []    # index of right child or -1
    parent = []   # index of parent or -1
    height = []   # height of the subtree rooted at the node
    root = [-1]   # one-element cell so nested functions can update it

    def new_node(x, p):
        key.append(x); left.append(-1); right.append(-1); parent.append(p); height.append(0)
        return len(key) - 1

    def pull_up(v):
        while v != -1:
            lh = height[left[v]] if left[v] != -1 else -1
            rh = height[right[v]] if right[v] != -1 else -1
            height[v] = 1 + (lh if lh > rh else rh)
            v = parent[v]

    def insert(x):
        if root[0] == -1:
            root[0] = new_node(x, -1)
            return
        v = root[0]
        while True:
            if x == key[v]:
                return
            if x < key[v]:
                if left[v] == -1:
                    left[v] = new_node(x, v)
                    pull_up(v)
                    return
                v = left[v]
            else:
                if right[v] == -1:
                    right[v] = new_node(x, v)
                    pull_up(v)
                    return
                v = right[v]

    def delete(x):
        v = root[0]
        while v != -1 and key[v] != x:
            v = left[v] if x < key[v] else right[v]
        if v == -1:
            return
        if left[v] != -1 and right[v] != -1:
            # Two children: copy the successor's key, then delete the successor
            # node instead (it has no left child, so at most one child).
            s = right[v]
            while left[s] != -1:
                s = left[s]
            key[v] = key[s]
            v = s
        # v now has at most one child: splice it out.
        child = left[v] if left[v] != -1 else right[v]
        p = parent[v]
        if child != -1:
            parent[child] = p
        if p == -1:
            root[0] = child
        elif left[p] == v:
            left[p] = child
        else:
            right[p] = child
        pull_up(p)

    out = []
    for line in lines[1:1 + n]:
        parts = line.split()
        if not parts:
            continue
        op = parts[0]
        if op == "INSERT":
            insert(int(parts[1]))
        elif op == "DELETE":
            delete(int(parts[1]))
        elif op == "HEIGHT":
            r = root[0]
            out.append(str(height[r] if r != -1 else -1))
    sys.stdout.write("\n".join(out))

main()
