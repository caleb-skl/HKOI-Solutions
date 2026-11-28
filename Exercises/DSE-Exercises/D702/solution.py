import sys
lines = sys.stdin.read().splitlines()
N = int(lines[0])
st = []
out = []
for line in lines[1:1 + N]:
    parts = line.split()
    op = parts[0]
    if op == "PUSH":
        st.append(int(parts[1]))
    elif op == "TOP":
        out.append(str(st[-1]) if st else "Empty")
    elif op == "POP":
        if st:
            st.pop()
        else:
            out.append("Cannot pop")
    elif op == "SIZE":
        out.append(str(len(st)))
print("\n".join(out))
