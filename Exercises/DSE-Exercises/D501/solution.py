import os, sys
if os.path.exists("account.txt"):
    data = open("account.txt").read().split()
else:
    data = sys.stdin.read().split()
nums = list(map(int, data))
N = nums[0] if nums else 0
print(sum(nums[1:1 + N]))
