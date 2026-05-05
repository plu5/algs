WORD = 'XMAS'


class CountRef:
    def __init__(self):
        self.count = 0


# i = index of the first letter in raw
# j = index of letter to check against in WORD
# PITFALL: do not initialise variables that are by-reference in
# python, like objects and lists, in parameter list, otherwise they
# will be the instance in subsequent calls
def rest_of_word_direction_matches(i, raw, j=1, directions_to_check=None,
                                   count=None):
    if count is None:
        count = CountRef()
    line_len = len(raw.split()[0]) + 1  # note there is \n at the end of lines
    direction_indices = {
        0: i-1,           # ←
        1: i+1,           # →
        2: i-line_len,    # ↑
        3: i+line_len,    # ↓
        4: i-line_len-1,  # ↖️
        5: i-line_len+1,  # ↗️
        6: i+line_len-1,  # ↙️
        7: i+line_len+1,  # ↘️
    }
    if directions_to_check is None:
        directions_to_check = list(range(len(direction_indices)))
    # print('@@ directions_to_check', directions_to_check)
    for dir_key, dir_i in direction_indices.items():
        if dir_key not in directions_to_check:
            continue
        # avoid out of range
        if dir_i < 0 or dir_i > len(raw)-1:
            directions_to_check.remove(dir_key)
            continue
        # avoid line wraparound
        if dir_key in [0, 4, 6] and int(i/line_len) != int((i-1)/line_len):
            directions_to_check.remove(dir_key)
            continue
        if dir_key in [1, 5, 7] and int(i/line_len) != int((i+1)/line_len):
            directions_to_check.remove(dir_key)
            continue
        # check
        if raw[dir_i] == WORD[j]:
            # print('@@', raw[dir_i])
            if j == len(WORD)-1:
                count.count += 1
            else:
                rest_of_word_direction_matches(dir_i, raw, j+1, [dir_key],
                                               count)
    return count.count


def part1(raw):
    i = 0
    count = 0
    while i < len(raw):
        letter_pos = raw.find(WORD[0], i)
        if letter_pos == -1:
            break
        # print(letter_pos, raw[letter_pos])
        count += rest_of_word_direction_matches(letter_pos, raw)
        i = letter_pos + 1
    return count


# unused bc i ended up doing it another way. but what this does is
# find the AS locations in any direction given M location
def rest_of_word_diagonal_matches(i, raw, j=2, directions_to_check=None,
                                  letter_locations=None):
    if letter_locations is None:
        letter_locations = {}
    line_len = len(raw.split()[0]) + 1  # note there is \n at the end of lines
    direction_indices = {
        4: i-line_len-1,  # ↖️
        5: i-line_len+1,  # ↗️
        6: i+line_len-1,  # ↙️
        7: i+line_len+1,  # ↘️
    }
    if directions_to_check is None:
        directions_to_check = [4, 5, 6, 7]
    # print('@@ directions_to_check', directions_to_check)
    for dir_key, dir_i in direction_indices.items():
        if dir_key not in directions_to_check:
            continue
        # avoid out of range
        if dir_i < 0 or dir_i > len(raw)-1:
            directions_to_check.remove(dir_key)
            continue
        # avoid line wraparound
        if dir_key in [0, 4, 6] and int(i/line_len) != int((i-1)/line_len):
            directions_to_check.remove(dir_key)
            continue
        if dir_key in [1, 5, 7] and int(i/line_len) != int((i+1)/line_len):
            directions_to_check.remove(dir_key)
            continue
        # check
        if raw[dir_i] != WORD[j]:
            if dir_key in letter_locations:
                del letter_locations[dir_key]
                directions_to_check.remove(dir_key)
                continue
        else:
            # print('@@', raw[dir_i])
            if dir_key not in letter_locations:
                letter_locations[dir_key] = [dir_i]
            else:
                letter_locations[dir_key].append(dir_i)
            if j == len(WORD)-1:
                # directions_matching.append(dir_key)
                pass
            else:
                rest_of_word_diagonal_matches(dir_i, raw, j+1, [dir_key],
                                              letter_locations)
    return letter_locations


def valid_i_new(i, i_new, dir_key, raw):
    line_len = len(raw.split()[0]) + 1  # note there is \n at the end of lines
    # avoid out of range
    if i_new < 0 or i_new > len(raw)-1:
        return False
    # avoid line wraparound
    if dir_key in [0, 4, 6] and int(i/line_len) != int((i-1)/line_len):
        return False
    if dir_key in [1, 5, 7] and int(i/line_len) != int((i+1)/line_len):
        return False
    return True


# i = location of A
def has_two_diagonals(i, raw):
    line_len = len(raw.split()[0]) + 1  # note there is \n at the end of lines
    direction_indices = {
        4: i-line_len-1,  # ↖️
        5: i-line_len+1,  # ↗️
        6: i+line_len-1,  # ↙️
        7: i+line_len+1,  # ↘️
    }
    direction_pairs = [(4, 7), (5, 6)]
    num_diagonals = 0
    for pair in direction_pairs:
        i1 = direction_indices[pair[0]]
        i2 = direction_indices[pair[1]]
        both_valid = valid_i_new(i, i1, pair[0], raw)\
            and valid_i_new(i, i2, pair[1], raw)
        if not both_valid:
            return False
        if (raw[i1] == 'M' and raw[i2] == 'S')\
           or (raw[i1] == 'S' and raw[i2] == 'M'):
            num_diagonals += 1
    return num_diagonals == 2


def part2(raw):
    i = 0
    count = 0
    while i < len(raw):
        letter_pos = raw.find('A', i)
        if letter_pos == -1:
            break
        if has_two_diagonals(letter_pos, raw):
            count += 1
        i = letter_pos + 1
    return count


sample = """\
MMMSXXMASM
MSAMXMSMSA
AMXSXMAAMM
MSAMASMSMX
XMASAMXAMM
XXAMMXXAMA
SMSMSASXSS
SAXAMASAAA
MAMMMXMMMM
MXMXAXMASX
"""

actual = """\
"""

if __name__ == '__main__':
    print("Part 1 sample:", part1(sample))
    print("Part 1 actual:", part1(actual))
    print("Part 2 sample:", part2(sample))
    print("Part 2 actual:", part2(actual))
