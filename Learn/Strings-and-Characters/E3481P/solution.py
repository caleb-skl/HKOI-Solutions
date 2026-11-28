secret = input()
guess = input()
reveal = ["_"] * len(secret)
for i in range(len(secret)):
    if secret[i] == guess:
        reveal[i] = guess
print(''.join(reveal))
