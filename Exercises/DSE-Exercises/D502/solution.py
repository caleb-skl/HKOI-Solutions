import os, re, sys
if os.path.exists("weather.txt"):
    text = open("weather.txt").read()
else:
    text = sys.stdin.read()
temps = []
for line in text.splitlines():
    m = re.search(r"(\d+)\s*degrees", line)
    if m:
        temps.append(int(m.group(1)))
print(min(temps), max(temps))
