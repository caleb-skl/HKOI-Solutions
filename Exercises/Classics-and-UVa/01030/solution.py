import sys

def main():
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    n = int(data[0])
    circle = list(range(1, n + 1))
    holder = 0  # index of the soldier holding the sword (soldier 1 first)
    killed = []
    while len(circle) > 1:
        victim = (holder + 1) % len(circle)
        killed.append(circle.pop(victim))
        # The sword passes to the soldier now on the holder's left: the one
        # who stood immediately after the victim.
        holder = victim % len(circle)
    print(" ".join(map(str, killed)))
    print(circle[0])

main()
