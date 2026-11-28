N = int(input())
if 10 <= N % 100 <= 20:
    suffix = "th"
else:
    suffix = {1: "st", 2: "nd", 3: "rd"}.get(N % 10, "th")
print(f"{N}{suffix}")
