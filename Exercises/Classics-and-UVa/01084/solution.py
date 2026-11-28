import sys

def main():
    data = sys.stdin.readline()
    if not data.strip():
        return
    n = int(data.strip())
    if n == 1:
        print("A 1", flush=True)
        return
    cand = 1
    for i in range(2, n + 1):
        print(f"Q {cand} {i}", flush=True)
        ans = sys.stdin.readline().strip()
        if ans == "1":
            cand = i
    print(f"A {cand}", flush=True)

main()
