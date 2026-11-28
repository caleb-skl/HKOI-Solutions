from collections import deque
import sys
lines = sys.stdin.read().splitlines()
N = int(lines[0])
q = deque()
out = []
for line in lines[1:1 + N]:
    parts = line.split()
    op = parts[0]
    if op == "PUSH":
        q.append(int(parts[1]))
    elif op == "FRONT":
        out.append(str(q[0]) if q else "Empty")
    elif op == "POP":
        if q:
            q.popleft()
        else:
            out.append("Cannot pop")
    elif op == "SIZE":
        out.append(str(len(q)))
print("\n".join(out))
