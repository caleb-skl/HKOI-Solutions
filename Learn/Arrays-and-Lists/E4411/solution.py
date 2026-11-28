n = int(input())
tokens = input().split()
counts = [0] * 3
for i in range(n):
    value = int(tokens[i])
    counts[value] = counts[value] + 1
print(counts[0], counts[1], counts[2])
