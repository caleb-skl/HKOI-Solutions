def show(v):
    print(int(v) if v == int(v) else v)

x = int(input())
x += 3
show(x)
x -= 2
show(x)
x *= 4
show(x)
x /= 3
show(x)
x %= 5
show(x)
