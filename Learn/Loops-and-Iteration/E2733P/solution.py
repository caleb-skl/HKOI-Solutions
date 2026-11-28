low, high = map(int, input().split())
temperature = input()
checked = 0
while temperature != "END":
    temperature = int(temperature)
    checked += 1
    if temperature < low:
        print("Too Cold")
        break
    if temperature > high:
        print("Too High")
        break
    temperature = input()
else:
    print("All Clear", checked)
