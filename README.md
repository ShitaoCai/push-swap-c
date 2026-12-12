# push_swap

`push_swap` is a command-line program, which takes distinct signed integers and prints the stack operations needed to sort them in ascending order. The first integer starts at the top of stack A.
Stack B starts empty and serves as temporary storage. The goal is to put every
value back in A, smallest first, while keeping the move count low.

The stacks are doubly linked lists with pointers to both ends, so rotations in
either direction can relink nodes without shifting array elements. `main.c`
handles options and cleanup, `src/parsing/` validates input and builds stack A,
and `src/sorting/` chooses the moves. `src/operations/` applies and reports them.

## Team contributions

I designed the doubly linked stacks and implemented the 11 stack operations, selection sort and chunk sort. My teammate implemented input validation, stack construction and the disorder calculation.

# Instructions

Run `make` to build `push_swap` and the bundled Libft and `ft_printf` libraries.

```sh
make
./push_swap 3 1 4 2
./push_swap --medium --bench 3 1 4 2
```

Use `--simple`, `--medium` or `--complex` to force a strategy. `--adaptive` is the default. In normal mode, sorted input and no arguments produce no output. Invalid input prints `Error` and a
newline to stderr.

`--bench` keeps the move list on stdout and reports the initial disorder as a
percentage, the strategy used and its complexity, and the total and per-operation
counts on stderr. Put all flags before the integers.

If you have a compatible checker, run it with the same integers in the same
order. It prints `OK` when A is sorted and B is empty.

# Sorting strategies

The complexity bounds below describe the number of printed stack operations.

## Simple strategy — selection sort

Find the smallest remaining value in A, rotate it to the top by the shorter
route, and push it to B. Stop when only the largest value remains in A, then
push every value back from B. Each extraction can take O(n) rotations, so the
strategy uses **O(n²)** moves and **O(1)** extra space beyond the stacks.

## Medium strategy — chunk sort

Give each value a rank, starting at zero for the smallest. Split the ranks into
chunks of about √n values. For each chunk, scan A once, pushing matching ranks
to B and rotating past the others. Chunks go to B in ascending order, so the
chunk with the largest ranks ends up on top of B.

To bring the values back, take the largest remaining rank in B, rotate B to it
by the shorter direction (`rb` or `rrb`), and push it to A with `pa`.

There are about √n chunk passes through A, each costing O(n) moves, which is
O(n√n). Returning the values costs one `pa` each plus the rotations in B. The
largest remaining rank is always inside the top few chunks of B, so each
return takes O(√n) rotations and the returns total O(n√n) as well. Together
that gives **O(n√n)** moves. Each node stores one rank, and the strategy uses
**O(1)** extra space beyond the node and stack storage. Rank assignment
compares values without generating stack moves.

## Complex Strategy - Binary Radix Sort

Give each value a rank, starting at zero for the smallest. Then sort by the bits of the rank, one bit per pass, starting from the least significant bit. On pass k, every element whose bit k is 1 is rotated to the bottom of A with `ra`, and every element whose bit k is 0 is pushed to B. Once A has been fully scanned, B is emptied back onto A with `pa`. Each pass is stable: elements keep their relative order within each group, because pushing to B and popping back reverses the order twice. After the pass for the highest bit of n - 1, the stack is sorted by rank, so the loop stops. This is checked by the disorder ratio before each pass, so the loop can stop earlier if the stack is already in order.

Each element is moved at most twice per pass, once by `ra` or `pb` and once by `pa`, so each pass uses at most **O(n)** moves. There are at most ⌈log₂ n⌉ passes, which gives **O(n log n)** moves in total. The rank assignment and the disorder ratio check compare values without generating stack moves. The strategy uses **O(1)** extra space beyond the node and stack storage.

## Adaptive strategy

Disorder is the fraction of pairs that appear in the wrong order: 0 for a
sorted stack and 1 for a reversed one. Adaptive measures it once, before any
move, and returns immediately if it is zero. Otherwise the score picks the
method:

| Initial disorder | Method | Move bound |
| --- | --- | --- |
| Below 0.2 | Selection sort | O(n²) |
| 0.2 to below 0.5 | Chunk sort | O(n√n) |
| 0.5 and above | Radix sort | O(n log n) |

Selection sort is used where the input is already close
to sorted, and the O(n log n) radix sort is kept for heavily scrambled input,
where its cost does not depend on the starting order.

**Time.** Each method's bound is the one derived in its section above, counted in
printed operations. The disorder measurement compares values and prints
nothing.

**Space.** All three methods use O(1) extra space beyond the stacks, because the
ranks live in the nodes. Measuring disorder takes O(n²) comparisons but
no extra memory.

**Behaviour on nearly sorted input.** Selection sort rotates the smallest
remaining value to the top and pushes it, so it needs few rotations when values
are close to their final place. In our tests, inputs with only a few displaced
values cost about 2 to 3 operations per number. Inputs shuffled in blocks grow
faster, up to the O(n²) bound claimed above.

# Resources

- push_swap specification (version 1.0) — operation rules, evaluation requirements,
  and performance benchmarks.
- Manual pages `man 2 write`, `man 3 malloc`, and `man 1 make` — output,
  memory allocation, and build rules.
- Wikipedia: [Radix sort](https://en.wikipedia.org/wiki/Radix_sort),
  [Selection sort](https://en.wikipedia.org/wiki/Selection_sort),
  [Big O notation](https://en.wikipedia.org/wiki/Big_O_notation) — background on
  the algorithms and complexity classes used.
- Wikipedia: [Inversion (discrete mathematics)](https://en.wikipedia.org/wiki/Inversion_(discrete_mathematics))
  — the pair-counting idea behind the disorder metric.

## AI usage

AI assistants were used to explain sorting and complexity concepts, plan and
break up the work, simulate and review the chunk and adaptive sorters, assist
with move reporting and parser refactoring, test correctness and memory
handling, and organize this README. All AI-generated content was reviewed and
understood before being used.
