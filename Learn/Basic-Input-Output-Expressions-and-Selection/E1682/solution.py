N = int(input())
if N % 100 in (11, 12, 13):
    print("Special")
elif N % 10 == 1:
    print("One")
else:
    print("Other")
