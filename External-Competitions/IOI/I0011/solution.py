# IOI 2000 "Palindrome" (as served on the judge page):
# read one line and print YES if it reads the same
# forwards and backwards (case-sensitive), else NO.
# Note: the page's second sample ("Adb3bAd" -> NO) does
# not follow from this definition -- that string IS a
# palindrome -- see the README.

import sys

def solve():
    lines = sys.stdin.read().split("\n")
    s = lines[0] if lines else ""
    print("YES" if s == s[::-1] else "NO")

solve()
