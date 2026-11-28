import sys

def main():
    data = sys.stdin.read().split()
    if not data:
        return
    N = int(data[0])
    M = int(data[1])
    rows = data[2:2 + N]
    heights = [0] * M
    total = 0
    for i in range(N):
        row = rows[i]
        for j in range(M):
            heights[j] = heights[j] + 1 if row[j] == "1" else 0
        # f(j) = sum over l<=j of min(heights[l..j]); submatrices ending at (i, j) = f(j)
        stack = []  # (height, index, f value at that index)
        for j in range(M):
            h = heights[j]
            while stack and stack[-1][0] >= h:
                stack.pop()
            if stack:
                pj, pf = stack[-1][1], stack[-1][2]
                fj = h * (j - pj) + pf
            else:
                fj = h * (j + 1)
            stack.append((h, j, fj))
            total += fj
    print(total)

main()
