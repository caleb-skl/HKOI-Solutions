import sys
from itertools import permutations

COLOURS = "ROYGBP"

def feedback(code, guess):
    blacks = sum(1 for i in range(4) if code[i] == guess[i])
    common = sum(1 for ch in guess if ch in code)
    return blacks, common - blacks

def main():
    lines = [ln for ln in sys.stdin.read().split("\n") if ln.strip() != ""]
    if not lines:
        return
    n = int(lines[0].split()[0])
    guesses = []
    for ln in lines[1:1 + n]:
        parts = ln.split()
        guesses.append((parts[0], int(parts[1]), int(parts[2])))
    sols = []
    for cand in permutations(COLOURS, 4):
        code = "".join(cand)
        if all(feedback(code, g) == (b, w) for g, b, w in guesses):
            sols.append(code)
    if len(sols) == 0:
        print("No solution")
    elif len(sols) == 1:
        print(sols[0])
    else:
        print("Not yet defined")

main()
