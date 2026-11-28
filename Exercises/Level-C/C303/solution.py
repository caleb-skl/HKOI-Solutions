import sys

def main():
    n = int(sys.stdin.read().split()[0])
    if n % 4 not in (0, 3):
        print(-1)
        return
    alice = []
    start = 1
    if n % 4 == 3:
        alice += [1, 2]  # 1 + 2 = 3, matching bag 3 for Carlos
        start = 4
    # Pair i with (start + n) - i inside [start, n]; every pair sums to start + n.
    # There is an even number of pairs, so give half of them to Alice.
    pairs = [(i, start + n - i) for i in range(start, (start + n) // 2 + 1) if i < start + n - i]
    for idx, (a, b) in enumerate(pairs):
        if idx % 2 == 0:
            alice += [a, b]
    print(len(alice))
    print(" ".join(map(str, alice)))

main()
