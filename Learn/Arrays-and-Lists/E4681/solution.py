h, w = map(int, input().split())
print(w, h)
for output_row in range(w):
    for output_column in range(h):
        source_row = output_column
        source_column = output_row
        print(source_row, source_column)
