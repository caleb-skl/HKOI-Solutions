import sys
a, b = map(int, sys.stdin.read().split()[:2])
larger = a if a > b else b
print(larger)
