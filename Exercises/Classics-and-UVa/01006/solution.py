import sys

def main():
    data = list(map(int, sys.stdin.buffer.read().split()))
    if len(data) < 2:
        return
    balance = data[0]
    n = data[1]
    payments = data[2:2 + n]
    total = 0
    for p in payments:
        balance -= p
        if balance <= 0 and total < 32750:
            balance += 250
            total += 250
    print(f"${total}")

main()
