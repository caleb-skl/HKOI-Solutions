import sys

def main():
    data = sys.stdin.read().split()
    if not data:
        return
    n = int(data[0])
    words = data[1:1 + n]
    words.sort(key=lambda s: s.lower())
    print(" ".join(words))

main()
