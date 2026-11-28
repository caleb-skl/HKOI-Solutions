import sys
data = list(map(int, sys.stdin.read().split()))
N = data[0]
nums = data[1:]
valid = len(nums) == N and all(100 < x < 50000 for x in nums) and all(nums[i] > nums[i - 1] for i in range(1, len(nums)))
print("Valid" if valid else "Invalid")
