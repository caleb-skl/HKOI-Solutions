word = input()
target = input()
pos = [i + 1 for i, ch in enumerate(word) if ch == target]
if pos:
    for p in pos:
        print(p)
else:
    print("None")
