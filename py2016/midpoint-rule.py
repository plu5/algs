from numpy import linspace

def var_input(prompt):
    while True:
        try:
            value = int(input(prompt))
        except ValueError:
            print('invalid input')
        else:
            break
    return value

lower_limit = var_input('lower limit: ')
upper_limit = var_input('upper limit: ')
strip_num = var_input('number of strips: ')
strip_width = (upper_limit - lower_limit) / strip_num
value_list = []

for x in linspace(lower_limit + (strip_width / 2), upper_limit - (strip_width / 2), strip_num):
    value_list.append(1/(1+x**2))

#print(value_list)
area = strip_width * sum(y for y in value_list)
print(area)
