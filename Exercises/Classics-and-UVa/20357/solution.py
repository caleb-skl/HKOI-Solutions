import sys

def main():
    data = list(map(int, sys.stdin.buffer.read().split()))
    if not data:
        return
    coins = [1, 5, 10, 25, 50]
    mx = max(data)
    ways = [0] * (mx + 1)
    ways[0] = 1
    for c in coins:
        for a in range(c, mx + 1):
            ways[a] += ways[a - c]
    out = []
    for n in data:
        if ways[n] == 1:
            out.append(f"There is only 1 way to produce {n} cents change.")
        else:
            out.append(f"There are {ways[n]} ways to produce {n} cents change.")
    sys.stdout.write("\n".join(out))

main()
