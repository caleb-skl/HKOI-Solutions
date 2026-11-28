word = input()
target = input()
print(''.join(ch for ch in word if ch != target))
