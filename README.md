![panda pic](panda.png)
# gnl_tests

A test suite for the 42 project get_next_line.

## Setup

Clone it into the root of your get_next_line repository, so that the sources are in `../`:

```
get_next_line/
├── get_next_line.c, get_next_line_utils.c, get_next_line.h
├── get_next_line_bonus.c, get_next_line_utils_bonus.c, get_next_line_bonus.h
└── gnl_tests/
```

Run every script from inside `gnl_tests/`.

## Usage

| Command                   | Tests                                                                                            |
| ------------------------- | ------------------------------------------------------------------------------------------------ |
| `bash run_tests.sh`       | `get_next_line` (mandatory), incl. additional tests from Tripouille and bonus tests.             |
| `bash run_bonus_tests.sh` | bonus: several fds, stdin, pipes, invalid fds; every run with valgrind and with AddressSanitizer |

Each script compiles and runs the tests with several `BUFFER_SIZE` values (1 up to 10000000). Output per test: `name  passed / total`, green or red; failed cases print input, expected and actual result.

Single build with make:

```sh
make [all|private|bonus] BUFFER_SIZE=5 EXTRA_FLAGS="-fsanitize=address"
make fclean
```

Run `make fclean` after changing flags: make does not rebuild when only flags change.

## Requirements

`cc`, `make`, `bash`, `valgrind` (bonus script). AddressSanitizer comes with gcc/clang.


