import sys

def main():
    data = sys.stdin.read().split()
    n, k = int(data[0]), int(data[1])
    print("Second" if n % (k + 1) == 0 else "First")

main()
