N = int(input())
items = []
for i in range(1, N + 1):
    items.append("Clap" if i % 7 == 0 or "7" in str(i) else str(i))
for start in range(0, N, 10):
    print(" ".join(items[start:start + 10]))
