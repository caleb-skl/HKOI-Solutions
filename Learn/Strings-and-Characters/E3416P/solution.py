word = input()
position = int(input())
replacement = input()
print(word[:position - 1] + replacement + word[position:])
