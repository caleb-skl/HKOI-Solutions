import sys
from collections import OrderedDict

def main():
    lines = sys.stdin.buffer.read().split(b"\n")
    if not lines:
        return
    first = lines[0].split()
    if len(first) < 2:
        return
    C = int(first[0])
    Q = int(first[1])
    cache = OrderedDict()
    out = []
    used = 0
    for ln in lines[1:]:
        if used >= Q:
            break
        if not ln.strip():
            continue
        used += 1
        parts = ln.split()
        if parts[0] == b"GET":
            key = int(parts[1])
            if key in cache:
                cache.move_to_end(key)
                out.append(str(cache[key]))
            else:
                out.append("-1")
        else:  # SET
            key = int(parts[1])
            val = int(parts[2])
            if key in cache:
                cache[key] = val
                cache.move_to_end(key)
            else:
                if len(cache) >= C:
                    cache.popitem(last=False)
                cache[key] = val
    sys.stdout.write("\n".join(out))

main()
