import sys

def main():
    lines = sys.stdin.read().split("\n")
    if not lines or not lines[0].strip():
        return
    first = lines[0].split()
    m, q = int(first[0]), int(first[1])
    table = [None] * m
    filled = 0
    out = []

    def scan_from(i):
        # Yield bucket indices i, i+1, ... wrapping around the whole table,
        # as the statement's "at or after bucket i" describes.
        for step in range(m):
            yield (i + step) % m

    def find_pos(x):
        for j in scan_from(x % m):
            if table[j] == x:
                return j
        return -1

    for line in lines[1:1 + q]:
        parts = line.split()
        if not parts:
            continue
        op = parts[0]
        x = int(parts[1])
        i = x % m
        if op == "INSERT":
            if filled == m:
                table[i] = x
            else:
                for j in scan_from(i):
                    if table[j] is None:
                        table[j] = x
                        filled += 1
                        break
        elif op == "DELETE":
            j = find_pos(x)
            if j != -1:
                table[j] = None
                filled -= 1
        elif op == "FIND":
            if table[i] is None:
                out.append("0")
            else:
                j = find_pos(x)
                out.append(str(j) if j != -1 else "0")
        elif op == "CHECK":
            j = find_pos(x)
            out.append(str(j) if j != -1 else "0")
    sys.stdout.write("\n".join(out))

main()
