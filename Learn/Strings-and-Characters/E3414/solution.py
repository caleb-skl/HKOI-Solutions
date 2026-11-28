word = input()
print(''.join('*' if ch in 'aeiou' else ch for ch in word))
