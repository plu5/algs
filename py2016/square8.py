number = 1

for i in range(1000):
    square = number ** 2
    if int(repr(square)[-1]) == 8:
        print(number, square)
        exit
    number += 1
print("Done")

# alternatively you could do num % 10 (works only for positive numbers)
# for positive numbers, the remainder of dividing by 10 is always the last digit.
