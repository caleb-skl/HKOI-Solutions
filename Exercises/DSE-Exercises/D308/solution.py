S = input().strip()
T = input().strip()
overlap = 0
start = 0
while True:
    i = S.find(T, start)
    if i == -1:
        break
    overlap += 1
    start = i + 1
print(overlap)
print(S.count(T))
