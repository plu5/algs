from argparse import ArgumentParser

parser = ArgumentParser(
    description='Prepares FFMETADATA ini file with skips for given skips.')
parser.add_argument(
    'skips', metavar='SKIPS', type=str, nargs='+',
    help='Skips in the format 00:00-00:00 or 00:00:00-00:00:00')

# utility consts to help formatting
HEADER = ';FFMETADATA1'
CHAPTER_HEAD = '\n[CHAPTER]\nTIMEBASE=1/1'
START = '\nSTART='
END = '\nEND='
TITLE = '\ntitle='

output = HEADER


def toSeconds(time):
    """`time' (string) in the format 00:00 or 00:00:00 to total seconds (int)
"""
    time = time.split(':')
    if len(time) == 2:
        return int(time[0]) * 60 + int(time[1])
    elif len(time) == 3:
        return int(time[0]) * 60 * 60 + int(time[1]) * 60 + int(time[2])


def splitTimes(skip):
    """`skip' (string) in the format START-END split on the hyphen with START and
END returned individually."""
    times = skip.split('-')
    return times[0], times[1]


def formatSkip(skip):
    """given skip (string) formats it in FFMETADATA"""
    start_time, end_time = splitTimes(skip)
    return START + str(toSeconds(start_time)) + END + str(toSeconds(end_time))


def formatInbetween(skip, next_skip):
    """given skip and next_skip (both strings) formats the interval inbetween
in FFMETADATA"""
    skip_end = str(splitTimes(skip)[1])
    next_skip_start = str(splitTimes(next_skip)[0])
    return formatSkip(skip_end + '-' + next_skip_start)


skips = parser.parse_args().skips

# add opening
first_skip_start = str(splitTimes(skips[0])[0])
output += CHAPTER_HEAD + formatSkip(
    '00:00-' + first_skip_start) + TITLE + 'opening'

# add skips and chapters in between
for i, skip in enumerate(skips):
    output += CHAPTER_HEAD + formatSkip(skip) + TITLE + 'skip'
    if i <= len(skips) - 2:
        output += CHAPTER_HEAD + formatInbetween(
            skip, skips[i + 1]) + TITLE + 'not'

# add ending -- for now just end at four hours, because I know it will be past
#  the last skip. in future maybe get the total time of the film or
#  programmatically a time we know is past last skip.
last_skip_end = str(splitTimes(skips[len(skips) - 1])[1])
output += CHAPTER_HEAD + formatSkip(
    last_skip_end + '-04:00:00') + TITLE + 'ending'

print(output)
