import sys

def main():
    lines = sys.stdin.read().split("\n")
    if not lines or not lines[0].strip():
        return
    n = int(lines[0].split()[0])
    diners = []
    for line in lines[1:1 + n]:
        if not line.strip():
            continue
        name, t = line.rsplit(None, 1)
        diners.append((int(t), name.strip(), int(t)))
    diners.sort(key=lambda x: x[0])  # Python's sort is stable
    sys.stdout.write("\n".join(f"{name} {t}" for _, name, t in diners))

main()
