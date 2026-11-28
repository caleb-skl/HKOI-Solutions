N = input().strip()
groups = []
while len(N) > 3:
    groups.append(N[-3:])
    N = N[:-3]
groups.append(N)
print(','.join(reversed(groups)))
