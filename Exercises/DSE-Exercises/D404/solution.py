N = int(input())
table = [[float(x) for x in input().split()] for _ in range(N)]
M = int(input())
for _ in range(M):
    parts = input().split()
    S, E, T = int(parts[0]), int(parts[1]), parts[2]
    if T == 'A':
        fare = table[min(S, E) - 1][max(S, E) - 1]
    else:
        fare = table[max(S, E) - 1][min(S, E) - 1]
    print(f"{fare:.1f}")
