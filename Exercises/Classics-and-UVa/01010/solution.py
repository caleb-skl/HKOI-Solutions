import sys

def main():
    data = list(map(int, sys.stdin.buffer.read().split()))
    if not data:
        return
    n = data[0]
    vals = data[1:1 + n]
    best = 0
    cur = 0
    for v in vals:
        cur = max(0, cur + v)
        best = max(best, cur)
    print(best)

main()
