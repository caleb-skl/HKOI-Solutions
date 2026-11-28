S = input()
if S.count('@') == 1:
    at = S.index('@')
    print("Valid" if 0 < at < len(S) - 1 else "Invalid")
else:
    print("Invalid")
