S = input()
ok = not S.startswith('.') and not S.endswith('.') and '..' not in S
print("Valid" if ok else "Invalid")
