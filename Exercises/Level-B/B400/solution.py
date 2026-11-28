import sys

def main():
    data = sys.stdin.read().split()
    if not data:
        return
    a = int(data[0])
    MOD = 10 ** 9 + 7
    # Fermat's little theorem: a^(MOD-2) is the inverse, since MOD is prime.
    print(pow(a, MOD - 2, MOD))

main()
