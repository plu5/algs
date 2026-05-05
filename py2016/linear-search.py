A = [7, 3, 1, 5, 0]
v = 0
i = 0

for i in range(i, len(A)):
    if A[i] == v:
        break
    i += 1 # else (if A[i]!=v)
    if i >= len(A):
        i = None
print(i)

# alternatively
i = 0
for i in range(i, len(A)):
    if A[i] != v and i < len(A):
        i += 1
    else:
        if i >= len(A):
            i = None
        break
print(i)

# alternatively
i = 0
for i in range(i, len(A)):
    if A[i] == v or i >= len(A):
        if i >= len(A):
            i = None
        break
    i += 1
print(i)

# alternatively
i = 0
for i in range(i, len(A)):
    if A[i] == v:
        break
    elif i >= len(A):
        i = None
        break
    else:
        i += 1
print(i)
