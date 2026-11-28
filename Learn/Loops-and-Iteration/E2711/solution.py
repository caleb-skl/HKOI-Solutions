upper_bound = int(input())
stop_value = int(input())
for number in range(1, upper_bound + 1):
    if number == stop_value:
        break
    if number % 2 == 0:
        continue
    print(number)
print("Done")
