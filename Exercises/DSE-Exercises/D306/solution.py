import re
s = input().strip()
valid = False
if s.count("@") == 1:
    user, host = s.split("@")
    user_ok = (1 <= len(user) <= 10 and re.fullmatch(r"[A-Za-z0-9.\-_+]+", user) is not None
               and not user.startswith(".") and not user.endswith(".") and ".." not in user)
    host_ok = (1 <= len(host) <= 20 and re.fullmatch(r"[A-Za-z0-9.\-]+", host) is not None
               and "." in host and not host[0] in ".-" and not host[-1] in ".-"
               and ".." not in host and "--" not in host)
    valid = user_ok and host_ok
print("Valid" if valid else "Invalid")
