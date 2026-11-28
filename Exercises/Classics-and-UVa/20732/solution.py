import sys
sys.setrecursionlimit(10000)

def sequences(source, target):
    n = len(source)
    res = []
    ops = []
    stack = []
    def dfs(pushed, popped):
        if popped == n:
            res.append(" ".join(ops))
            return
        # push next source character (lexicographically 'i' comes before 'o')
        if pushed < n:
            stack.append(source[pushed])
            ops.append("i")
            dfs(pushed + 1, popped)
            ops.pop()
            stack.pop()
        # pop if the top matches the next needed target character
        if stack and stack[-1] == target[popped]:
            ch = stack.pop()
            ops.append("o")
            dfs(pushed, popped + 1)
            ops.pop()
            stack.append(ch)
    dfs(0, 0)
    return res

def main():
    lines = [ln.strip() for ln in sys.stdin.read().split("\n") if ln.strip()]
    out = []
    for i in range(0, len(lines) - 1, 2):
        out.extend(sequences(lines[i], lines[i + 1]))
    sys.stdout.write("\n".join(out))

main()
