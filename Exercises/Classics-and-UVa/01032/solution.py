import sys

def construction(n):
    # The classical explicit construction for the N-queens problem.
    # Returns `order`: order[row - 1] is the 1-based column of the queen
    # placed in that row. Take the even columns, then the odd columns,
    # with adjustments when n mod 6 is 2 or 3.
    evens = list(range(2, n + 1, 2))  # 2, 4, 6, ...
    odds = list(range(1, n + 1, 2))   # 1, 3, 5, ...
    if n % 6 == 2:
        # In the odd columns: swap 1 and 3, and move 5 to the end.
        odds[0], odds[1] = odds[1], odds[0]
        odds.append(odds.pop(2))
    elif n % 6 == 3:
        # Move 2 to the end of the even columns, and 1, 3 to the end of
        # the odd columns.
        evens = evens[1:] + evens[:1]
        odds = odds[2:] + odds[:2]
    return evens + odds

def main():
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    n = int(data[0])
    if n == 1:
        print("1 1")
        return
    order = construction(n)
    row_of_col = [0] * (n + 1)
    for r, c in enumerate(order, start=1):
        row_of_col[c] = r
    sys.stdout.write("\n".join(f"{c} {row_of_col[c]}" for c in range(1, n + 1)))

main()
