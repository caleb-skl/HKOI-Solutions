N = int(input())
best_name, best_score, tied = None, -1, False
for _ in range(N):
    parts = input().split()
    name, score = parts[0], int(parts[1])
    if score > best_score:
        best_name, best_score, tied = name, score, False
    elif score == best_score:
        tied = True
print("Draw" if tied else best_name)
