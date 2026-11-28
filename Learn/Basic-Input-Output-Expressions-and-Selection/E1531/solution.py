number = int(input())
hundreds = number // 100
remaining = number % 100
tens = remaining // 10
units = remaining % 10
print(hundreds, tens, units)
