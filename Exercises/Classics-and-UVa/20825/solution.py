import sys

def count_paths(W, H, blocked):
    # monotone paths (south / east) from (1, 1) to (W, H) avoiding blocked cells
    dp = [[0] * (H + 1) for _ in range(W + 1)]
    for s in range(1, W + 1):
        for a in range(1, H + 1):
            if (s, a) in blocked:
                dp[s][a] = 0
            elif s == 1 and a == 1:
                dp[s][a] = 1
            else:
                dp[s][a] = dp[s - 1][a] + dp[s][a - 1]
    return dp[W][H]

def main():
    lines = sys.stdin.read().split("\n")
    out = []
    i = 0
    N = len(lines)
    while i < N:
        # find the next non-blank line: a data set header "W H"
        while i < N and lines[i].strip() == "":
            i += 1
        if i >= N:
            break
        parts = lines[i].split()
        i += 1
        if len(parts) < 2:
            continue
        W, H = int(parts[0]), int(parts[1])
        if W == 0 and H == 0:
            break
        blocked = set()
        for _ in range(W):
            if i >= N:
                break
            nums = list(map(int, lines[i].split()))
            i += 1
            if nums:
                street = nums[0]
                for a in nums[1:]:
                    blocked.add((street, a))
        out.append(str(count_paths(W, H, blocked)))
    sys.stdout.write("\n".join(out))

main()
