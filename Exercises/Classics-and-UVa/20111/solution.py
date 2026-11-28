import sys

def lcs(a, b):
    n = len(a)
    dp = [0] * (n + 1)
    for x in a:
        prev = 0
        for j in range(1, n + 1):
            tmp = dp[j]
            if x == b[j - 1]:
                dp[j] = prev + 1
            elif dp[j - 1] > dp[j]:
                dp[j] = dp[j - 1]
            prev = tmp
    return dp[n]

def main():
    lines = []
    for ln in sys.stdin.read().split("\n"):
        nums = [int(t) for t in ln.split()]
        if nums:
            lines.append(nums)
    out = []
    i = 0
    while i < len(lines):
        n = lines[i][0]
        correct_ranks = lines[i + 1]
        # correct chronological sequence: events sorted by their correct rank
        correct_seq = [e + 1 for e in sorted(range(n), key=lambda e: correct_ranks[e])]
        i += 2
        while i < len(lines) and len(lines[i]) == n:
            student_ranks = lines[i]
            student_seq = [e + 1 for e in sorted(range(n), key=lambda e: student_ranks[e])]
            out.append(str(lcs(correct_seq, student_seq)))
            i += 1
    sys.stdout.write("\n".join(out))

main()
