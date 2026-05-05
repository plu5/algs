# So essentially find the path through a maze with the least amount of
# turns. Score +1 per tile move, +1000 per rotation (i.e. 1 * number
# of moves + 1000 * number of times direction changed).
# They all start facing east, and if making the first move requires turning to
# face another direction, this should be counted as well.
FACING = '>'  # east
DIRECTIONS = '<>^v'
SCORE_MOVE = 1
SCORE_TURN = 1000
TILE_FREE = '.'
TILE_WALL = '#'
TILE_START = 'S'
TILE_END = 'E'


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


# returns list of cardinal directions reindeer can move into
def cardinal_free(at, cur_map):
    res = []
    for direction in DIRECTIONS:
        i = direction_index(at, direction, cur_map)
        if i is not None and cur_map[i] == TILE_FREE:
            res.append(direction)
    return res


def test_cardinal_free():
    assert cardinal_free(5, """\
#..
#.#
#S.
""") == ['^']


def directly_facing_wall(at, cur_map):
    i = direction_index(at, FACING, cur_map)
    if i is not None and cur_map[i] == TILE_WALL:
        return True
    return False


def deadend(at, cur_map):
    possible_directions = cardinal_free(at, cur_map)
    if len(possible_directions) == 1 and directly_facing_wall(at, cur_map):
        return True
    return False


def test_deadend():
    global FACING
    FACING = '>'
    assert deadend(1, "..#")


class Path:
    def __init__(self):
        self.score = 0
        self.steps = []


def path_till_stuck(at, cur_map, route_i=0, paths=None):
    global FACING
    if paths is None:
        paths = {0: Path()}
    possible_directions = cardinal_free(at, cur_map)
    print('pathing', route_i, at, possible_directions)
    for direction in possible_directions:
        at2 = direction_index(at, direction, cur_map)
        print(direction, at2)
        paths[route_i].score += SCORE_MOVE
        if direction != FACING:
            FACING = direction
            paths[route_i].score += SCORE_TURN
        # if (not deadend(at2, cur_map)):
        if at2 not in paths[route_i].steps:
            paths[route_i].steps.append(at2)
            path_till_stuck(at2, cur_map, route_i, paths)
        else:
            print('deadend')
            del paths[route_i]
        route_i += 1
        paths[route_i] = Path()
    return paths


def part1(raw):
    at = raw.find(TILE_START)
    paths = path_till_stuck(at, raw)
    return paths
    # score_possibilities = []
    # possible_directions = cardinal_free(at, raw)
    # for direction in possible_directions:
    #     i = score_possibilities
    #     score_possibilities.append(SCORE_MOVE)
    #     if direction != FACING:
    #         score_possibilities[i] += SCORE_TURN


def part2(raw):
    pass


sample = """\
###############
#.......#....E#
#.#.###.#.###.#
#.....#.#...#.#
#.###.#####.#.#
#.#.#.......#.#
#.#.#####.###.#
#...........#.#
###.#.#####.#.#
#...#.....#.#.#
#.#.#.###.#.#.#
#.....#...#.#.#
#.###.#.#.#.#.#
#S..#.....#...#
###############
"""

actual = """\
"""

if __name__ == '__main__':
    print("Part 1 sample:", part1(sample))
    print("Part 1 actual:", part1(actual))
    print("Part 2 sample:", part2(sample))
    print("Part 2 actual:", part2(actual))
