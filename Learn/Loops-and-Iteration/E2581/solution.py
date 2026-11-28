M = int(input())
for i in range(M + 1):
    if i == 0:
        print(" " * M + "#")
    else:
        print(" " * (M - i) + "#" + " " * (2 * i - 1) + "#")
