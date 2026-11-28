time_text, period = input().split()
h, m, s = time_text.split(':')
hour = int(h)
minute = int(m)
second = int(s)
if period == "AM":
    hour24 = 0 if hour == 12 else hour
else:
    hour24 = 12 if hour == 12 else hour + 12
print(hour24)
print(minute)
print(second)
