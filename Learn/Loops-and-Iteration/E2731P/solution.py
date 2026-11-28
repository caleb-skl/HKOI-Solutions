limit = int(input())
for value in range(1, 7):
    print(value)
    if value * value > limit:
        break
else:
    print("Complete")
print("Done")
