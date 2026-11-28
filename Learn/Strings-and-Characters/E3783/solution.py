S = input()
allowed = all(ch.isalnum() or ch in '.+' for ch in S)
dots_ok = not S.startswith('.') and not S.endswith('.') and '..' not in S
print("Valid" if allowed and dots_ok else "Invalid")
