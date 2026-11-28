N = int(input())
half = N // 2
for i in range(N):
    dist = abs(i - half)
    width = N - 2 * dist
    if width == 1:
        print(" " * dist + "#")
    else:
        print(" " * dist + "#" + " " * (width - 2) + "#")
