import sys

def feasible(perm):
    stack = []
    nxt = 1
    n = len(perm)
    for want in perm:
        while nxt <= n and (not stack or stack[-1] != want):
            stack.append(nxt)
            nxt += 1
        if stack and stack[-1] == want:
            stack.pop()
        else:
            return False
    return True

def main():
    data = list(map(int, sys.stdin.buffer.read().split()))
    out = []
    i = 0
    while i < len(data):
        n = data[i]
        if n == 0:
            break
        m = data[i + 1]
        i += 2
        for _ in range(m):
            perm = data[i:i + n]
            i += n
            out.append("Yes" if feasible(perm) else "No")
        out.append("")
    sys.stdout.write("\n".join(out))

main()
