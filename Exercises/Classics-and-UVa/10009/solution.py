import sys
sys.setrecursionlimit(10000)

COLUMNS = [[1, 4, 8], [2, 5, 9, 13], [3, 6, 10, 14, 17], [7, 11, 15, 18], [12, 16, 19]]
NE = [[1, 2, 3], [4, 5, 6, 7], [8, 9, 10, 11, 12], [13, 14, 15, 16], [17, 18, 19]]
SE = [[3, 7, 12], [2, 6, 11, 16], [1, 5, 10, 15, 19], [4, 9, 14, 18], [8, 13, 17]]
LINES = COLUMNS + NE + SE
# Fill order chosen so that lines are completed as early as possible:
# the NE line {1,2,3} first, then the SE line {3,7,12}, then {4,5,6,7}, ...
ORDER = [1, 2, 3, 7, 12, 4, 5, 6, 8, 9, 10, 11, 13, 14, 15, 16, 17, 18, 19]

def main():
    a = list(map(int, sys.stdin.buffer.read().split()))
    target = [sum(a[cell - 1] for cell in line) for line in LINES]
    cell_lines = {cell: [] for cell in range(1, 20)}
    for li, line in enumerate(LINES):
        for cell in line:
            cell_lines[cell].append(li)
    rem_sum = target[:]
    rem_cells = [len(line) for line in LINES]
    used = [False] * 20
    count = [0]

    def feasible(li, v):
        # after tentatively placing v, can line li still reach its target?
        ns = rem_sum[li] - v
        nc = rem_cells[li] - 1
        if nc == 0:
            return ns == 0
        if ns <= 0:
            return False
        if nc == 1:
            return ns <= 19 and not used[ns] and ns != v
        if nc == 2:
            # ns must be the sum of two distinct unused numbers (both != v)
            for x in range(1, 20):
                if x == v or used[x]:
                    continue
                y = ns - x
                if y > x and y <= 19 and y != v and not used[y]:
                    return True
            return False
        # min/max achievable with nc distinct unused numbers (excluding v)
        small = 0
        cnt = 0
        x = 1
        while cnt < nc:
            if x != v and not used[x]:
                small += x
                cnt += 1
            x += 1
        if ns < small:
            return False
        large = 0
        cnt = 0
        x = 19
        while cnt < nc:
            if x != v and not used[x]:
                large += x
                cnt += 1
            x -= 1
        return ns <= large

    def dfs(idx):
        if idx == 19:
            count[0] += 1
            return
        cell = ORDER[idx]
        ls = cell_lines[cell]
        for v in range(1, 20):
            if used[v]:
                continue
            if all(feasible(li, v) for li in ls):
                used[v] = True
                for li in ls:
                    rem_sum[li] -= v
                    rem_cells[li] -= 1
                dfs(idx + 1)
                for li in ls:
                    rem_sum[li] += v
                    rem_cells[li] += 1
                used[v] = False

    dfs(0)
    print(count[0])

main()
