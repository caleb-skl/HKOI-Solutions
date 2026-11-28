import sys

def next_perm(a):
    i = len(a) - 2
    while i >= 0 and a[i] >= a[i + 1]:
        i -= 1
    if i < 0:
        return False
    j = len(a) - 1
    while a[j] <= a[i]:
        j -= 1
    a[i], a[j] = a[j], a[i]
    a[i + 1:] = reversed(a[i + 1:])
    return True

def main():
    lines = sys.stdin.read().split("\n")
    if len(lines) < 2:
        return
    k = int(lines[0].split()[1])
    a = sorted(lines[1].strip())
    out = ["".join(a)]
    for _ in range(k - 1):
        next_perm(a)
        out.append("".join(a))
    sys.stdout.write("\n".join(out))

main()
