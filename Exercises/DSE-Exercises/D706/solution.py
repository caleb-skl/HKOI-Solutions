import sys
lines = sys.stdin.read().splitlines()
N = int(lines[0])
cap = N + 5
buf = [0] * cap
head = 0
size = 0
out = []
for line in lines[1:1 + N]:
    parts = line.split()
    op = parts[0]
    if op == "PUSH":
        buf[(head + size) % cap] = int(parts[1])
        size += 1
    elif op == "FRONT":
        out.append(str(buf[head]) if size else "Empty")
    elif op == "POP":
        if size:
            head = (head + 1) % cap
            size -= 1
        else:
            out.append("Cannot pop")
    elif op == "SIZE":
        out.append(str(size))
print("\n".join(out))
