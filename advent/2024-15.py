def valid_i_new(i, i_new, direction, cur_map):
    line_len = len(cur_map.split()[0]) + 1
    # avoid out of range
    if i_new < 0 or i_new > len(cur_map)-1:
        return False
    # avoid line wraparound
    if direction == '<' and int(i/line_len) != int((i-1)/line_len):
        return False
    if direction == '>' and int(i/line_len) != int((i+1)/line_len):
        return False
    return True


def direction_index(i, direction, cur_map):
    line_len = len(cur_map.split()[0]) + 1
    i_new = -1
    if direction == '<':
        i_new = i-1
    elif direction == '>':
        i_new = i+1
    elif direction == '^':
        i_new = i-line_len
    elif direction == 'v':
        i_new = i+line_len
    return i_new if valid_i_new(i, i_new, direction, cur_map) else None


def free_spot_in_direction(i, direction, cur_map):
    i = direction_index(i, direction, cur_map)
    while i and cur_map[i] != '.':
        if cur_map[i] == '#':  # wall
            return None
        i = direction_index(i, direction, cur_map)
    return i


def num_boxes_in_direction(i, direction, cur_map):
    num = 0
    i = direction_index(i, direction, cur_map)
    while i and cur_map[i] == 'O':
        num += 1
        i = direction_index(i, direction, cur_map)
    return num


def distance(i, j):
    return abs(i - j)


def move(direction, cur_map):
    at = cur_map.find('@')
    new_cur_map = list(cur_map)  # allow modification
    i = direction_index(at, direction, cur_map)
    free_spot = free_spot_in_direction(at, direction, cur_map)
    if free_spot:
        if i == free_spot:
            new_cur_map[at] = '.'
            new_cur_map[i] = '@'
        else:
            new_cur_map[at] = '.'
            if distance(i, free_spot) == \
               num_boxes_in_direction(at, direction, cur_map):
                new_cur_map[i] = '@'
            while i != free_spot:
                i = direction_index(i, direction, cur_map)
                new_cur_map[i] = 'O'
    return ''.join(new_cur_map)


sample2_map_initial = """\
########
#..O.O.#
##@.O..#
#...O..#
#.#.O..#
#...O..#
#......#
########
"""


def test_move_left():
    assert move('<', sample2_map_initial) == sample2_map_initial


sample2_map_post_up = """\
########
#.@O.O.#
##..O..#
#...O..#
#.#.O..#
#...O..#
#......#
########
"""


def test_move_up():
    assert move('^', sample2_map_initial) == sample2_map_post_up


sample2_map_post_left = """\
########
#..@OO.#
##..O..#
#...O..#
#.#.O..#
#...O..#
#......#
########
"""


def test_move_box_left():
    assert move('>', sample2_map_post_up) == sample2_map_post_left


sample2_map_post_two_boxes_left = """\
########
#...@OO#
##..O..#
#...O..#
#.#.O..#
#...O..#
#......#
########
"""


def test_move_2boxes_left():
    assert move('>', sample2_map_post_left) == sample2_map_post_two_boxes_left


def test_move_left_again_blocked():
    assert move('>', sample2_map_post_two_boxes_left) ==\
        sample2_map_post_two_boxes_left


sample2_map_post_four_boxes_down = """\
########
#....OO#
##..@..#
#...O..#
#.#.O..#
#...O..#
#...O..#
########
"""


def test_move_4boxes_down():
    assert move('v', sample2_map_post_two_boxes_left) ==\
        sample2_map_post_four_boxes_down


def part1(raw):
    pass


def part2(raw):
    pass


sample = """\
##########
#..O..O.O#
#......O.#
#.OO..O.O#
#..O@..O.#
#O#..O...#
#O..O..O.#
#.OO.O.OO#
#....O...#
##########

<vv>^<v^>v>^vv^v>v<>v^v<v<^vv<<<^><<><>>v<vvv<>^v^>^<<<><<v<<<v^vv^v>^
vvv<<^>^v^^><<>>><>^<<><^vv^^<>vvv<>><^^v>^>vv<>v<<<<v<^v>^<^^>>>^<v<v
><>vv>v^v^<>><>>>><^^>vv>v<^^^>>v^v^<^^>v^^>v^<^v>v<>>v^v^<v>v^^<^^vv<
<<v<^>>^^^^>>>v^<>vvv^><v<<<>^^^vv^<vvv>^>v<^^^^v<>^>vvvv><>>v^<<^^^^^
^><^><>>><>^^<<^^v>>><^<v>^<vv>>v>>>^v><>^v><<<<v>>v<v<v>vvv>^<><<>^><
^>><>^v<><^vvv<^^<><v<<<<<><^v<<<><<<^^<v<^^^><^>>^<v^><<<^>>^v<v^v<v^
>^>>^v>vv>^<<^v<>><<><<v<<v><>v<^vv<<<>^^v^>^^>>><<^v>>v^v><^^>>^<>vv^
<><^^>^^^<><vvvvv^v<v<<>^v<v>v<<^><<><<><<<^^<<<^<<>><<><^^^>^^<>^>v<>
^^>vv<^v^v<vv>^<><v<^v>^^^>>>^^vvv^>vvv<>>>^<^>>>>>^<<^v>^vvv<>^<><<v>
v^^>>><<^^<>>^v^<v^vv<>v^<<>^<^v^v><^<<<><<^<v><v<>vv>>v><v^<vv<>v^<<^
"""

sample2 = """\
########
#..O.O.#
##@.O..#
#...O..#
#.#.O..#
#...O..#
#......#
########

<^^>>>vv<v>>v<<
"""

actual = """\
"""

if __name__ == '__main__':
    print("Part 1 sample:", part1(sample))
    print("Part 1 actual:", part1(actual))
    print("Part 2 sample:", part2(sample))
    print("Part 2 actual:", part2(actual))
