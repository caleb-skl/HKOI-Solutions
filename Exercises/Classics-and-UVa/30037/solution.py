import sys

def solve_case(times):
    a = sorted(times)
    n = len(a)
    trips = []  # list of tuples of names (times) crossing in one trip
    total = 0
    if n == 1:
        trips.append((a[0],))
        total = a[0]
        return total, trips
    m = n
    # ferry the two slowest at a time while more than 3 remain on the left
    while m > 3:
        x, y = a[m - 2], a[m - 1]  # two slowest remaining
        # Option 1: a0,a1 cross; a0 returns; x,y cross; a1 returns
        cost1 = a[1] + a[0] + y + a[1]
        # Option 2: a0,y cross; a0 returns; a0,x cross; a0 returns
        cost2 = y + a[0] + x + a[0]
        if cost1 <= cost2:
            trips += [(a[0], a[1]), (a[0],), (x, y), (a[1],)]
            total += cost1
        else:
            trips += [(a[0], y), (a[0],), (a[0], x), (a[0],)]
            total += cost2
        m -= 2
    if m == 3:
        trips += [(a[0], a[2]), (a[0],), (a[0], a[1])]
        total += a[2] + a[0] + a[1]
    elif m == 2:
        trips += [(a[0], a[1])]
        total += a[1]
    return total, trips

def main():
    data = list(map(int, sys.stdin.buffer.read().split()))
    blocks = []
    i = 0
    while i < len(data):
        n = data[i]
        i += 1
        if n == 0:
            break
        times = data[i:i + n]
        i += n
        total, trips = solve_case(times)
        lines = [str(total)]
        for t in trips:
            lines.append(" ".join(map(str, t)))
        blocks.append("\n".join(lines))
    sys.stdout.write("\n\n".join(blocks))

main()
