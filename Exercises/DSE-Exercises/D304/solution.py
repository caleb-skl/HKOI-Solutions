import sys
lines = [ln.strip() for ln in sys.stdin.read().splitlines() if ln.strip()]
word = lines[0]
guessed = set()
for g in lines[1:]:
    guessed.add(g)
    print(" ".join(ch if ch in guessed else "_" for ch in word))
    if all(ch in guessed for ch in word):
        break
