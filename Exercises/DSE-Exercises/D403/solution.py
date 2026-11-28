from collections import Counter
tiles = Counter(input().strip())
N = int(input())
for _ in range(N):
    word = Counter(input().strip())
    print("Yes" if all(tiles[ch] >= cnt for ch, cnt in word.items()) else "No")
