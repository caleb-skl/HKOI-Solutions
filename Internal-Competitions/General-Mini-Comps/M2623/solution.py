import sys

def solve() -> None:
    data = list(map(int, sys.stdin.buffer.read().split()))
    if not data:
        return
    n, m = data[0], data[1]
    xs = data[2:2 + n]
    known = 0
    unknown = 0
    for x in xs:
        if x == -1:
            unknown += 1
        else:
            known += x
    rest = m - known  # pests left for the unknown plots, each of which needs >= 1
    if unknown == 0:
        # every plot is exact: consistent only if the total already matches
        print(1 if rest == 0 else 0)
    elif rest < unknown:
        print(0)  # not enough pests left (or the known sum already exceeds m)
    elif unknown == 1 or rest == unknown:
        print(1)  # one unknown plot takes all the rest, or each takes exactly 1
    else:
        print(-1)  # at least two unknown plots and slack: multiple ways

if __name__ == "__main__":
    solve()
