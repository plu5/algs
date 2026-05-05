def var_input(prompt):
    while True:
        try:
            value = int(input(prompt))
        except ValueError:
            print('invalid input')
        else:
            break
    return value

A = [1, 1, 1, 1]
B = [1, 1, 1, 1]
# if len(A) == len(B)
C = [0] * (len(A) + 1)

for i in reversed(range(0, len(A))):
    if A[i] == 1:
        if B[i] == 1:
            C[i] = 1
        else:
            C[i+1] = 1
    else:
        C[i+1] = B[i]
    print(C)

print(C)
