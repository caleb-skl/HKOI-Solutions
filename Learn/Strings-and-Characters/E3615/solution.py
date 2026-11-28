text = input()
pattern = input()
count = 0
start = 0
while start <= len(text) - len(pattern):
    if text[start:start + len(pattern)] == pattern:
        count += 1
        start += len(pattern)
    else:
        start += 1
print(count)
