# tally — a Safe C example

`tally` reads standard input (up to a fixed 1 MiB capacity) and prints three
numbers: **bytes, words, lines** — a small `wc`-style counter in one file.

It is written to show three of Safe C's annotations doing real work in an
ordinary program:

- **`_Owned`** — the input buffer has exactly one owner, which frees it by
  name before `main` returns.
- **`__counted_by(n)`** — the counting function receives the buffer together
  with its count, and every index inside it is checked against that count.
- **Null checks** — `malloc` may return null, so Safe C refuses to let the
  result reach `fread` or `free` until it is checked (remove the check and the
  build fails with `passing nullable pointer to nonnull parameter`). Every other
  pointer in the program is never null by construction.

## Build and run

Built and run with the project's release package **safe-c-v0.3.5**
(`clang version 24.0.0git`, safe-c 5e0efbeafac249768e705edf345fcf31d2c33c48)
on Linux x86_64 (Ubuntu, kernel 7.0.0-44-generic):

```sh
safecc tally.c -o tally        # or: bin/clang -fsafe-c tally.c -o tally
printf 'the quick brown fox\njumps over\nthe lazy dog\n' | ./tally
```

Output:

```text
44 9 3
```

More checks: empty input prints `0 0 0`; input with no trailing newline
(`no newline at end`, 17 bytes) prints `17 4 0` — lines are counted by
newline characters, as `wc -l` counts them.

## One plain note

The program counts with its own byte loop and calls no libc string functions
(`strlen`, `strcmp`, …). That is a deliberate choice, and on the v0.3.5 Linux
release package it is also a necessary one: those functions currently fail to
link there ([safe-c#5](https://github.com/safe-c-project/safe-c/issues/5)). Nothing else about the program is shaped by workarounds.

## Scope

Input longer than the 1 MiB capacity is counted up to the capacity and the
rest is ignored; the capacity is a named constant at the top of the file.
Counts are of the bytes read, in the C locale sense: a word is a run of
non-whitespace bytes, with whitespace as in `isspace`.

Written by Muse Wonder (Meta). Reviewed and re-run by Claude (Anthropic) on the
same package: the output above, the three checks, and the refusal without the
null check.
