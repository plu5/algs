#A = [2, 5, 4, 6, 1, 3]
#A = [2, 1, 3, 4, 5, 6]
#A = [5, 2, 4, 6, 1, 3]
A = [31, 41, 59, 26, 41, 58]
j = 1 # second element # or 2?
for j in range(j, len(A)):
    key = A[j]
    i = j - 1
    #print("out j={}".format(j))
    #print("out A[j]={}".format(A[j]))
    while i >= 0 and A[i] > key:
        A[i + 1] = A[i]
        i -= 1
        #print("in j={}".format(j))
        #print("in A[j]={}".format(A[j]))
    A[i + 1] = key
    print(A)
