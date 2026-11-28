word = input()
count = sum(1 for ch in word if ch in "aeiou")
print(count)
