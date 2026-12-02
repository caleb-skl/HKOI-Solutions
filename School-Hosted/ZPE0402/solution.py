import sys

# ZPE0402 Reverse Pyramid Pattern: like ZPE0401 but
# with validation (re-prompt until 5 <= level <= 10)
# and a centred reverse pyramid: row i is i spaces
# followed by 2 * (level - i) - 1 letter o's.
def main():
    tokens = iter(sys.stdin.read().split())
    level = None
    while level is None:
        print("How many levels (5-10)?")
        try:
            v = int(next(tokens))
        except StopIteration:
            return
        if v < 5:
            print("Input at least 5 levels.")
        elif v > 10:
            print("Input at most 10 levels.")
        else:
            level = v
    print()
    for i in range(level):
        print(" " * i + "o" * (2 * (level - i) - 1))

main()
