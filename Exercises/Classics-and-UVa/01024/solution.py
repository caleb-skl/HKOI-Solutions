import sys

def add(a, b):
    i, j, carry = len(a) - 1, len(b) - 1, 0
    out = []
    while i >= 0 or j >= 0 or carry:
        s = carry
        if i >= 0:
            s += ord(a[i]) - 48
            i -= 1
        if j >= 0:
            s += ord(b[j]) - 48
            j -= 1
        out.append(chr(48 + s % 10))
        carry = s // 10
    return "".join(reversed(out)).lstrip("0") or "0"

def main():
    lines = [ln.strip() for ln in sys.stdin.read().split("\n") if ln.strip()]
    if len(lines) < 2:
        return
    print(add(lines[0], lines[1]))

main()
