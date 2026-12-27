*This project has been created as part of the 42 curriculum by mahadout, ltabbiz.*

# push_swap

## Description

**push_swap** sorts a list of integers using two stacks, `a` and `b`, and a
very limited set of instructions. The program prints the shortest sequence of
instructions it can find, one per line, and the goal is to keep that number of
operations as low as possible.

At the start, stack `a` holds the given integers (no duplicates) and stack `b`
is empty. At the end, `a` must be sorted in ascending order (smallest on top)
and `b` must be empty.

The instructions available:

| Instruction | Effect |
|-------------|--------|
| `sa` / `sb` / `ss` | swap the first two elements of a / b / both |
| `pa` / `pb` | push the top of b onto a / the top of a onto b |
| `ra` / `rb` / `rr` | rotate a / b / both up (first element becomes last) |
| `rra` / `rrb` / `rrr` | reverse rotate a / b / both (last element becomes first) |

The project contains:

- **`push_swap`** (mandatory): computes and prints the instructions. It embeds
  four strategies: *simple*, *medium*, *complex* and *adaptive*.
- **`checker`** (bonus): reads instructions on standard input, applies them to
  the stack and prints `OK` or `KO`.

### Contributions

The project was done by two learners:

- **mahadout** and **ltabbiz** worked together on the mandatory part
  (`push_swap`); mahadout did most of it.
- **ltabbiz** worked on the bonus part (the `checker` program).

Both learners understand and can explain every part of the code.

### Project structure

```
.
├── Makefile
├── README.md
├── mandatory/
│   ├── header/          push_swap.h
│   └── *.c              push_swap sources
└── bonus/
    ├── header/          checker header
    └── *_bonus.c        checker sources (including get_next_line)
```

Main modules of the mandatory part:

| Module | Role |
|--------|------|
| `main.c` | entry point, wires everything together |
| `parse_inputs.c`, `parse_utils.c`, `validate.c`, `flags.c` | split arguments, validate numbers, read flags |
| `stack_init.c`, `stack.c`, `stack_moves.c`, `ops.c` | stack storage, the 11 instructions, counting and printing |
| `rank.c`, `disorder.c` | replace values by their rank, compute the disorder metric |
| `sort_router.c`, `sort_small.c`, `sort_simple.c`, `sort_medium.c`, `sort_medium_utils.c`, `sort_complex.c` | strategy selection and the algorithms |
| `bench.c`, `print_utils.c` | `--bench` report and output helpers |

## Instructions

### Compilation

```sh
make          # builds ./push_swap
make bonus    # builds ./checker
make clean    # removes object files
make fclean   # removes object files and binaries
make re       # fclean + all
```

Everything is compiled with `cc -Wall -Wextra -Werror`.

### Usage

```sh
./push_swap [strategy] [--bench] <integers...>
```

Numbers can be given as separate arguments or inside quoted strings
(`./push_swap "3 2 1" 5`).

Strategy flags (if several are given, the **last one wins**):

| Flag | Meaning |
|------|---------|
| `--simple` | force the simple algorithm, O(n²) |
| `--medium` | force the medium algorithm, O(n√n) |
| `--complex` | force the complex algorithm, O(n log n) |
| `--adaptive` | choose by disorder (this is also the default) |
| `--bench` | print statistics on **stderr** (disorder, strategy, total and per-instruction counts) |

`--bench` can be combined with any strategy flag, and repeating it has no
additional effect. Repeating or mixing strategy flags is not an error: for
example `./push_swap --simple --complex 3 2 1` runs the complex algorithm.

Errors (non-integer argument, empty argument, value outside the `int` range,
duplicate, unknown flag) print `Error` followed by a newline on **stderr**.
Without arguments the program prints nothing.

Examples:

```sh
./push_swap 2 1 3 6 5 8
./push_swap --medium 5 4 3 2 1
./push_swap --bench --complex $(shuf -i 0-9999 -n 100 | tr '\n' ' ')
./push_swap 0 one 2 3          # -> Error
```

### Checker (bonus)

```sh
ARG=$(shuf -i 0-9999 -n 100 | tr '\n' ' ')
./push_swap $ARG | ./checker $ARG       # OK
echo "sa" | ./checker 3 2 1             # KO
echo "foo" | ./checker 3 2 1            # Error
```

`checker` prints `OK` or `KO` on standard output, and `Error` on standard
error for invalid arguments or unknown/ill-formatted instructions.

### Testing and memory

```sh
ARG=$(shuf -i 0-9999 -n 500 | tr '\n' ' ')
./push_swap $ARG | wc -l
valgrind --leak-check=full ./push_swap $ARG > /dev/null
```

## Algorithms: choice and justification

### Common preparation

Before sorting, every value is replaced by its **rank** (0 to n-1). Sorting
then works on small consecutive integers, which makes chunking and bit
operations simple, regardless of the original values. The stacks are
implemented as **circular buffers** (`data`, `head`, `size`, `cap`), so each
instruction costs O(1): rotations only move the `head` index, and a push
or pop only changes `head` and `size`.

### Disorder metric

`disorder = (number of inversions) / (number of pairs)`, a value between 0
(sorted) and 1 (reversed). It is computed with a double loop, O(n²) time and
O(1) extra space, performed once per run.

### Strategies

**Simple, O(n²): selection sort.** Repeatedly bring the smallest remaining
value to the top of `a` with rotations, push it to `b` (`pb`), and when `a` is
empty push everything back (`pa`). Each of the n selections costs up to n
rotations, giving O(n²) instructions. It is trivial to reason about and is
excellent for already-nearly-sorted input.

**Medium, O(n√n): chunk sort.** Ranks are split into about √n chunks of about
√n values. Chunk by chunk, the values belonging to the current chunk are pushed
to `b`, so smaller chunks end up deeper in `b`. Then the largest value of `b`
is repeatedly brought to the top (searching only among the `remaining`
elements, rotating with `rb`) and pushed back with `pa`. Each of the n
elements costs about O(√n) rotations on average, hence O(n√n).

**Complex, O(n log n): binary LSD radix sort.** For each bit of the maximum
rank (about log₂ n bits), go through `a`: if the current bit is 1, `ra`;
otherwise `pb`; then push everything back with `pa`. Each pass costs O(n)
and there are O(log n) passes, so O(n log n). The number of instructions only
depends on n, not on the initial order.

**Adaptive.** Computes the disorder, then picks a strategy:

| Disorder | Strategy | Rationale |
|----------|----------|-----------|
| < 0.2 | simple, O(n²) | nearly sorted: few rotations are needed, low overhead |
| 0.2 to < 0.5 | medium, O(n√n) | middle ground |
| ≥ 0.5 | complex, O(n log n) | heavily disordered: the guaranteed bound wins |

The thresholds are the ones given by the subject. Note that random inputs have
a disorder of about 50 % (mean 49.99 %, standard deviation 3.3 % for n = 100
and 1.5 % for n = 500), so roughly half of the random inputs use the medium
algorithm and half the complex one. This is why the medium algorithm must
itself be efficient enough to pass the benchmarks.

**Small inputs.** For 2 to 5 elements (when no strategy flag is forced), a
dedicated routine handles the cases directly, which is shorter than the
general algorithms.

### Complexity (upper bounds)

| Strategy | Time (instructions) | Extra space |
|----------|--------------------|-------------|
| simple | O(n²) | O(1) besides the two stacks |
| medium | O(n√n) | O(1) |
| complex | O(n log n) | O(1) |
| disorder computation | O(n²) | O(1) |
| ranking | O(n²) | O(n) |

The stacks (two arrays of n integers) account for O(n) space in all cases.

### Measured results

Averages over random inputs (adaptive default mode, measured on the final
implementation):

| n | adaptive | simple | medium | complex |
|---|----------|--------|--------|---------|
| 100 | about 1072 (max 1114) | about 2669 | about 1060 | 1084 |
| 500 | about 8724 (max 11648) | about 62692 | about 11375 | 6784 |

The subject's benchmark thresholds are 700 / 1500 / 2000 instructions for 100
numbers and 5500 / 8000 / 12000 for 500 numbers.

Possible improvements: choosing the shortest rotation direction (`ra` or
`rra`) in the simple and small-input routines, and a sliding-window variant of
the chunk algorithm.

## Resources

- Wikipedia: [Big O notation](https://en.wikipedia.org/wiki/Big_O_notation),
  [Selection sort](https://en.wikipedia.org/wiki/Selection_sort),
  [Radix sort](https://en.wikipedia.org/wiki/Radix_sort),
  [Inversion (discrete mathematics)](https://en.wikipedia.org/wiki/Inversion_(discrete_mathematics)).
- Wikipedia: [Circular buffer](https://en.wikipedia.org/wiki/Circular_buffer).

### Use of AI

AI was used as a learning and review assistant, not as a code
generator for the final project:

- explaining the subject, stack concepts, enums and the sorting strategies;
- helping to design test commands, benchmarks and to check results with the
  checker and valgrind;

All code was written, tested and is understood by the team members, who can
explain any part of it.