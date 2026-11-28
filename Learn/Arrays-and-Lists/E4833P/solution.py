N = int(input())
values = list(map(int, input().split()))
squares = [value * value for value in values]
for square in squares:
    print(square)
