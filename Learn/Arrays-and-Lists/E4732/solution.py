N = int(input())
tiles = input().split()
if len(tiles) == 1 and len(tiles[0]) > 1:
    tiles = list(tiles[0])
word = input().strip()
result = "YES"
for letter in word:
    if letter in tiles:
        tiles.remove(letter)
    else:
        result = "NO"
        break
print(result)
