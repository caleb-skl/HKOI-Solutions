age = int(input())
has_id = int(input())
if age < 18:
    print("Too young")
else:
    if has_id == 1:
        print("Admit")
    else:
        print("Need ID")
