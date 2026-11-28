N, K = map(int, input().split())
for x in range(1, N + 1):
    print("Clap" if x % K == 0 else x)
