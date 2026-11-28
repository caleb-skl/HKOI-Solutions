import sys

def main():
    data = list(map(int, sys.stdin.buffer.read().split()))
    if not data:
        return
    n = data[0]
    vals = data[1:1 + n]
    total = sum(vals)
    # Maximum sub-array sum (Kadane) and minimum sub-array sum.
    best = cur = vals[0]
    for v in vals[1:]:
        cur = max(v, cur + v)
        best = max(best, cur)
    worst = cur = vals[0]
    for v in vals[1:]:
        cur = min(v, cur + v)
        worst = min(worst, cur)
    # A wrapping kept part is the whole ring minus a minimum sub-array.
    answer = max(best, total - worst)
    print(max(0, answer))

main()
