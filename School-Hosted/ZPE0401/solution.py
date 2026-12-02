import sys

# ZPE0401 Square Pattern with two symbols: prompt for
# the number of levels, print a blank line, then a
# level x level square whose row i is i asterisks
# followed by (level - i) letter o's.
def main():
    print("How many levels (5-10)?")
    data = sys.stdin.read().split()
    if not data:
        return
    level = int(data[0])
    print()
    for i in range(level):
        print("*" * i + "o" * (level - i))

main()
