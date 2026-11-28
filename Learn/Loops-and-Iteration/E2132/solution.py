K = int(input())
for x in range(1, 21):
    print("Clap" if x % K == 0 or str(K) in str(x) else x)
