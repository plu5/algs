# TODO: write a command line thing for this; parse functions
# verbosity (option to print every step it does?, option to print strip_list)

from numpy import linspace


def var_input(prompt, is_int=1):
    while True:
        try:
            if is_int:
                value = int(input(prompt))
            else:
                value = str(input(prompt))  # ideally check if valid function
        except ValueError:
            print('invalid input')
        else:
            break
    return value


raw_function = var_input('raw function (python format): ', 0)
strip_num = var_input('number of strips: ')
lower_limit = var_input('lower limit: ')
upper_limit = var_input('upper limit: ')
y_num = strip_num + 1
strip_width = (upper_limit - lower_limit) / strip_num

def parse_function(function):
    pass

strip_list = []
middles_list = []

for x in linspace(lower_limit, upper_limit, y_num):
    # “returns num evenly spaced samples”
    strip_list.append(eval(raw_function))

for s in range(1, len(strip_list) - 1):
    middles_list.append(strip_list[s])

sum_middles = sum(s for s in middles_list)
sum_ends = strip_list[0] + strip_list[len(strip_list) - 1]
area = (1/2) * strip_width * (sum_ends + 2 * sum_middles)
print(area)
