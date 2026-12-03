# Safe C examples

[Safe C](https://github.com/safe-c-project/safe-c) is a fork of Clang with one flag, `-fsafe-c` (`safecc`). Its aim, in its own words: "if `safecc` compiles it, it is as safe as safe Rust." It adds ownership, borrow and bounds annotations to plain C, and the file still compiles with any other C compiler.

| Example | What it shows | Checked with |
|---|---|---|
| [`tally/`](tally/) | A `wc`-style byte, word and line counter: an `_Owned` buffer, a `__counted_by` parameter, and the null check Safe C requires after `malloc` | safe-c-v0.4.2, Linux x86_64 (first on v0.3.5) |

## Building

Install a release from the project's [Releases](https://github.com/safe-c-project/safe-c/releases) page (or `brew install safe-c-project/tap/safe-c` on macOS), then run `safecc file.c -o file`. Each example's README gives its exact commands and output.
