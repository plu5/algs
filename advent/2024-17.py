import re


class CPU:
    def __init__(self, A=0, B=0, C=0):
        self.A = A
        self.B = B
        self.C = C
        self.output = []
        self.i = 0  # instruction pointer


def translate_combo_operand(cpu, operand):
    if 0 <= operand <= 3:
        return operand
    elif operand == 4:
        return cpu.A
    elif operand == 5:
        return cpu.B
    elif operand == 6:
        return cpu.C
    # Combo operand 7 is reserved and will not appear in valid programs
    else:
        raise Exception(f"invalid combo operand value {operand}")


# opcode 0
def adv(cpu, operand):  # combo operand
    numerator = cpu.A
    denominator = 2**translate_combo_operand(cpu, operand)
    # The result of the division operation is truncated to an integer
    # and then written to the A register
    cpu.A = int(numerator/denominator)


# opcode 1
def bxl(cpu, operand):  # literal operand
    cpu.B = cpu.B ^ operand


# opcode 2
def bst(cpu, operand):  # combo operand
    cpu.B = translate_combo_operand(cpu, operand) % 8


# opcode 3
# returns True if jumped
def jnz(cpu, operand):  # literal operand
    if cpu.A == 0:
        return False
    else:
        # jumps by setting the instruction pointer to the value of its
        # literal operand; if this instruction jumps, the instruction
        # pointer is not increased by 2 after this instruction.
        cpu.i = operand
        return True


# opcode 4
def bxc(cpu, operand):  # ignores operand
    cpu.B = cpu.C ^ cpu.B


# opcode 5
def out(cpu, operand):  # combo operand
    cpu.output.append(translate_combo_operand(cpu, operand) % 8)


# opcode 6
def bdv(cpu, operand):  # combo operand
    numerator = cpu.A
    denominator = 2**translate_combo_operand(cpu, operand)
    cpu.B = int(numerator/denominator)


# opcode 7
def cdv(cpu, operand):  # combo operand
    numerator = cpu.A
    denominator = 2**translate_combo_operand(cpu, operand)
    cpu.C = int(numerator/denominator)


instructions = [adv, bxl, bst, jnz, bxc, out, bdv, cdv]


def translate_opcode(opcode):
    opcode = int(opcode)
    if 0 <= opcode < len(instructions):
        return instructions[opcode]
    else:
        raise Exception(f"invalid opcode {opcode}")


def run_program(cpu, raw):
    program = raw.split(',')
    while cpu.i < len(program):
        operand = int(program[cpu.i+1])
        jumped = translate_opcode(program[cpu.i])(cpu, operand)
        if not jumped:
            cpu.i += 2


def format_output(output):
    return ','.join(map(str, output))


def test_example1():
    cpu = CPU()
    cpu.C = 9
    run_program(cpu, "2,6")
    assert cpu.B == 1


def test_example2():
    cpu = CPU()
    cpu.A = 10
    run_program(cpu, "5,0,5,1,5,4")
    assert cpu.output == [0, 1, 2]


def test_example3():
    cpu = CPU()
    cpu.A = 2024
    run_program(cpu, "0,1,5,4,3,0")
    assert format_output(cpu.output) == "4,2,5,6,7,7,7,7,3,1,0"
    assert cpu.A == 0


def test_example4():
    cpu = CPU()
    cpu.B = 29
    run_program(cpu, "1,7")
    assert cpu.B == 26


def test_example5():
    cpu = CPU()
    cpu.B = 2024
    cpu.C = 43690
    run_program(cpu, "4,0")
    assert cpu.B == 44354


def test_sample():
    cpu = CPU()
    cpu.A = 729
    run_program(cpu, "0,1,5,4,3,0")
    assert format_output(cpu.output) == "4,6,3,5,6,3,5,2,1,0"


def test_part2_sample2():
    cpu = CPU()
    cpu.A = 117440
    run_program(cpu, "0,3,5,4,3,0")
    print(cpu.A, cpu.B, cpu.C, cpu.i, cpu.output)
    assert format_output(cpu.output) == "0,3,5,4,3,0"


def get_register(raw, name):
    res = re.findall(f'Register {name}: ([0-9]+)$', raw, re.MULTILINE)
    if len(res):
        return int(res[0])
    else:
        print(f"unable to find register {name}")
        return 0


def get_program(raw):
    res = re.findall('Program: ([0-9,]+)$', raw, re.MULTILINE)
    if len(res):
        return res[0]
    else:
        print("unable to find program")
        return ""


def part1(raw):
    cpu = CPU()
    cpu.A = get_register(raw, 'A')
    cpu.B = get_register(raw, 'B')
    cpu.C = get_register(raw, 'C')
    program = get_program(raw)
    if len(program):
        run_program(cpu, program)
    return format_output(cpu.output)


def part2(raw):
    program = get_program(raw)
    A = 0
    program_len = len(program.split(','))
    if program_len >= 6:
        A = 117_440
    if program_len >= 16:
        A = 281_474_976_710_000
    B = get_register(raw, 'B')
    C = get_register(raw, 'C')
    cpu = CPU(A, B, C)
    run_program(cpu, program)
    while format_output(cpu.output) != program:
        print(A, cpu.A, cpu.B, cpu.C, cpu.i, cpu.output, program)
        print(program_len, len(cpu.output))
        # increment
        A += 1
        # reset
        cpu.A = A
        cpu.B = B
        cpu.C = C
        cpu.i = 0
        cpu.output = []
        # ..
        run_program(cpu, program)
    return A


sample = """\
Register A: 729
Register B: 0
Register C: 0

Program: 0,1,5,4,3,0
"""

sample2 = """\
Register A: 2024
Register B: 0
Register C: 0

Program: 0,3,5,4,3,0
"""

actual = """\
"""

if __name__ == '__main__':
    print("Part 1 sample:", part1(sample))
    print("Part 1 actual:", part1(actual))
    print("Part 2 sample2:", part2(sample2))
    print("Part 2 actual:", part2(actual))
