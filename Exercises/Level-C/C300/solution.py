import sys

def main():
    data = sys.stdin.read().split()
    n, m = int(data[0]), int(data[1])
    if m < n:
        print(-1)
        return
    a = [1] * n
    a[0] += m - n
    print(" ".join(map(str, a)))

main()
