import sys

def main():
    data = sys.stdin.read().split()
    n, m = int(data[0]), int(data[1])
    if n == 1 and m == 1:
        print("No")
        return
    dist = (n - 1) + (m - 1)
    print("Yes" if (10000 - dist) % 2 == 0 else "No")

main()
