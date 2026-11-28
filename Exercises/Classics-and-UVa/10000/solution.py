import sys

def main():
    raw = sys.stdin.read()
    lines = raw.split("\n")
    if not lines:
        return
    head = lines[0].replace(",", " ").split()
    n = int(head[0])
    m = int(head[1])
    words = []
    li = 1
    while len(words) < n and li < len(lines):
        for tok in lines[li].split():
            if tok and all(ch.isalpha() for ch in tok):
                words.append(tok)
        li += 1
    rest = "\n".join(lines[li:])
    letters = [ch for ch in rest if "A" <= ch <= "Z"]
    cube = {}
    pos = 0
    for z in range(m):
        for r in range(m):
            for c in range(m):
                cube[(z, r, c)] = letters[pos]
                pos += 1
    dirs = [(dz, dr, dc) for dz in (-1, 0, 1) for dr in (-1, 0, 1) for dc in (-1, 0, 1)
            if (dz, dr, dc) != (0, 0, 0)]

    def inside(p):
        return all(0 <= p[i] < m for i in range(3))

    password = []
    for w in words:
        L = len(w)
        best = None
        for z in range(m):
            for r in range(m):
                for c in range(m):
                    if cube[(z, r, c)] != w[0]:
                        continue
                    for d in dirs:
                        cells = [(z + i * d[0], r + i * d[1], c + i * d[2]) for i in range(L)]
                        if not all(inside(p) for p in cells):
                            continue
                        if any(cube[p] != w[i] for i, p in enumerate(cells)):
                            continue
                        before = (z - d[0], r - d[1], c - d[2])
                        after = (z + L * d[0], r + L * d[1], c + L * d[2])
                        keep = None
                        if inside(before):
                            keep = cube[before]
                        elif inside(after):
                            keep = cube[after]
                        if keep is not None and (best is None or keep < best):
                            best = keep
        if best is not None:
            password.append(best)
    print("".join(password))

main()
