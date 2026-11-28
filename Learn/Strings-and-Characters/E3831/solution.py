price_text = input().strip()
whole, tenth = price_text[1:].split('.')
tenths = int(whole) * 10 + int(tenth)
doubled = tenths * 2
print(f"${doubled // 10}.{doubled % 10}")
