import sys

MATCH = {")": "(", "]": "[", "}": "{"}
OPEN = set("([{")

def balanced(s):
    stack = []
    for ch in s:
        if ch in OPEN:
            stack.append(ch)
        elif ch in MATCH:
            if not stack or stack[-1] != MATCH[ch]:
                return False
            stack.pop()
    return not stack

def main():
    lines = sys.stdin.read().split("\n")
    if not lines:
        return
    n = int(lines[0].strip())
    out = []
    for i in range(1, n + 1):
        s = lines[i] if i < len(lines) else ""
        out.append("Yes" if balanced(s) else "No")
    sys.stdout.write("\n".join(out))

main()
