import sys

def main():
    data = list(map(int, sys.stdin.buffer.read().split()))
    if not data:
        return
    n, m = data[0], data[1]
    a = data[2:2 + n]
    idx = 2 + n
    out = []
    for _ in range(m):
        l1, r1, l2, r2 = data[idx], data[idx + 1], data[idx + 2], data[idx + 3]
        idx += 4
        left = a[l1 - 1:r1]
        right = a[l2 - 1:r2]
        merged = []
        i = j = 0
        while i < len(left) and j < len(right):
            if left[i] <= right[j]:
                merged.append(left[i]); i += 1
            else:
                merged.append(right[j]); j += 1
        merged.extend(left[i:])
        merged.extend(right[j:])
        a[l1 - 1:r2] = merged
        out.append(" ".join(map(str, merged)))
    sys.stdout.write("\n".join(out))

main()
