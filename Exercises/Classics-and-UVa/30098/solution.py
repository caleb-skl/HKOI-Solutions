import sys

def next_perm(chars):
    i = len(chars) - 2
    while i >= 0 and chars[i] >= chars[i + 1]:
        i -= 1
    if i < 0:
        return False
    j = len(chars) - 1
    while chars[j] <= chars[i]:
        j -= 1
    chars[i], chars[j] = chars[j], chars[i]
    chars[i + 1:] = reversed(chars[i + 1:])
    return True

def main():
    out = []
    for ln in sys.stdin.read().split("\n"):
        s = ln.strip()
        if s == "#":
            break
        if not s:
            continue
        chars = sorted(s)
        while True:
            out.append("".join(chars))
            if not next_perm(chars):
                break
        out.append("")
    sys.stdout.write("\n".join(out))

main()
