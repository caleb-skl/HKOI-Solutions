import sys

def main():
    n = int(sys.stdin.read().split()[0])
    if n <= 4:
        print(-1)
        return
    evens = list(range(2, n + 1, 2))
    odds = list(range(1, n + 1, 2))
    big_even = evens[-1]
    # Choose the first odd o* in {1, 3, 5} with o* = -big_even (mod 3);
    # then big_even + o* is divisible by 3 and greater than 3, hence composite.
    first = next(o for o in (1, 3, 5) if (big_even + o) % 3 == 0)
    rest = [o for o in odds if o != first]
    a = evens + [first] + rest
    print(" ".join(map(str, a)))

main()
