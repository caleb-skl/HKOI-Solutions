import sys
import re

QUOTED = re.compile(r'"([^"]*)"')

def main():
    lines = sys.stdin.read().split("\n")
    if not lines:
        return
    n = int(lines[0].strip())
    out = []
    for i in range(1, n + 1):
        line = lines[i] if i < len(lines) else ""
        spans = [(mm.start(), mm.end(), mm.group(1)) for mm in QUOTED.finditer(line)]
        s = spans[0][2]
        rest = line[spans[0][1]:].strip()
        cmd = rest.split()[0] if rest else ""
        if cmd == "Append":
            s = s + spans[1][2]
        elif cmd == "Insert":
            pos = int(rest.split()[1])
            ins = spans[1][2]
            if pos > len(s) + 1:
                s = s + ins
            else:
                p = max(pos - 1, 0)
                s = s[:p] + ins + s[p:]
        elif cmd == "Cut":
            target = spans[1][2]
            j = s.find(target)
            if j != -1:
                s = s[:j] + s[j + len(target):]
        elif cmd == "Replace":
            a, b = spans[1][2], spans[2][2]
            j = s.find(a)
            if j != -1:
                s = s[:j] + b + s[j + len(a):]
        out.append(f'Command #{i}: "{s}"')
    sys.stdout.write("\n".join(out))

main()
