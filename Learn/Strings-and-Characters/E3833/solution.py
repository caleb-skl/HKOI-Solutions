H, M, S = map(int, input().split())
if H == 0:
    h, period = 12, "AM"
elif H < 12:
    h, period = H, "AM"
elif H == 12:
    h, period = 12, "PM"
else:
    h, period = H - 12, "PM"
print(f"{h}:{M:02d}:{S:02d} {period}")
