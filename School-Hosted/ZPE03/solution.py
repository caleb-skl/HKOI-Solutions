# ZPE03 Compound Interest Table: principal 100, years
# 1..20, rates 3%..9% compounded annually; no input.
# The header and separator follow the rendered sample;
# amounts are 100 * (1 + rate) ** year with 2 decimals.
def main():
    print("\\rate(%)  3  4  5  6  7  8  9")
    print("year" + "-" * 57)
    for year in range(1, 21):
        cells = "".join(f"{100 * (1 + r / 100) ** year:8.2f}" for r in range(3, 10))
        print(f"{year} |{cells}")

main()
