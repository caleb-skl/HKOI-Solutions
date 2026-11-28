record = input()
parts = record.split("=")
key = parts[0]
value = parts[1]
print(key)
if value == "on":
    print("Enabled")
else:
    print("Disabled")
