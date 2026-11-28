import sys

def score(target, plate):
    diffs = 0
    total = 0
    for i in range(6):
        t = target[i]
        p = plate[i]
        if t != p:
            diffs += 1
            if i < 2:
                total += abs(ord(t) - ord(p))
            else:
                total += abs(int(t) - int(p))
    return (diffs, total)

def main():
    lines = [ln.strip() for ln in sys.stdin.read().split("\n") if ln.strip() != ""]
    if len(lines) < 2:
        return
    target = lines[0]
    n = int(lines[1])
    plates = lines[2:2 + n]
    best = None
    out = []
    for plate in plates:
        s = score(target, plate)
        if best is None or s < best:
            best = s
            out = [plate]
        elif s == best:
            out.append(plate)
    sys.stdout.write("\n".join(out))

main()
