target = int(input())
valid_wrong = 0
while True:
    guess = int(input())
    if guess < 1 or guess > 100:
        continue
    if guess == target:
        break
    valid_wrong += 1
print(valid_wrong)
