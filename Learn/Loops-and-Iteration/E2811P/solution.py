import sys

def solve():
    data = sys.stdin.read().strip().split()
    if not data:
        return
    a = int(data[0])
    b = int(data[1])
    K = int(data[2]) if len(data) > 2 else 0
    for _ in range(K):
        a, b = b, a + b
    print(a, b)

if __name__ == "__main__":
    solve()
