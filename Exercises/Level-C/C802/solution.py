import sys

def main():
    lines = sys.stdin.read().split("\n")
    lines = [ln.strip() for ln in lines if ln.strip()]
    if not lines:
        return
    h, w = map(int, lines[0].split())
    grid = lines[1:1 + h]
    # reach[i][j]: the exit can be reached from (i, j) moving only E/S.
    reach = [[False] * w for _ in range(h)]
    reach[h - 1][w - 1] = True
    for i in range(h - 1, -1, -1):
        for j in range(w - 1, -1, -1):
            if grid[i][j] == ".":
                if (i + 1 < h and reach[i + 1][j]) or (j + 1 < w and reach[i][j + 1]):
                    reach[i][j] = True
    path = []
    i = j = 0
    while (i, j) != (h - 1, w - 1):
        if j + 1 < w and grid[i][j + 1] == "." and reach[i][j + 1]:
            path.append("E")
            j += 1
        else:
            path.append("S")
            i += 1
    print("".join(path))

main()
