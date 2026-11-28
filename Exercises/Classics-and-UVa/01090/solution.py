import sys

def main():
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    n = int(data[0])
    vals = list(map(int, data[1:1 + n]))
    seen = set()
    out = []
    for a in vals:
        if a in seen:
            seen.discard(a)
            out.append("out")
        else:
            seen.add(a)
            out.append("in")
    sys.stdout.write("\n".join(out))

main()
