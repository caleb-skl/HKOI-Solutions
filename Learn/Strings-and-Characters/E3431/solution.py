text = input()
result = ""
for character in text:
    if character >= "0" and character <= "9":
        result = result + character
print(result)
