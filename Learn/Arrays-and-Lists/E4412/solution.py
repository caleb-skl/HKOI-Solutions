n = int(input())
tokens = input().split()
counts = [0] * 10
for i in range(n):
    digit = int(tokens[i])
    counts[digit] = counts[digit] + 1
print(" ".join(str(x) for x in counts))
