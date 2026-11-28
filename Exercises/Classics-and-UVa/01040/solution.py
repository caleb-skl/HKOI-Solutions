import sys

def main():
    data = list(map(int, sys.stdin.buffer.read().split()))
    if not data:
        return
    n = data[0]
    pre = data[1:1 + n]
    ino = data[1 + n:1 + 2 * n]
    inpos = {v: i for i, v in enumerate(ino)}
    out = []
    # Frames: (pre_start, in_start, size, expanded). Processed with an
    # explicit stack so that a degenerate (chain) tree cannot overflow
    # the call stack.
    stack = [(0, 0, n, False)]
    while stack:
        pre_l, in_l, size, expanded = stack.pop()
        if size == 0:
            continue
        root = pre[pre_l]
        if expanded:
            out.append(root)
            continue
        mid = inpos[root]
        left_size = mid - in_l
        right_size = size - left_size - 1
        stack.append((pre_l, in_l, size, True))
        stack.append((pre_l + 1 + left_size, mid + 1, right_size, False))
        stack.append((pre_l + 1, in_l, left_size, False))
    sys.stdout.write(" ".join(map(str, out)))

main()
