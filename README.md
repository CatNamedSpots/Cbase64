# b64

A C17 learning project for building a Base64 encoder and decoder from scratch.


## Layout

- `include/base64.h` will hold public declarations.
- `src/main.c` contains the executable entry point.
- `src/base64.c` is reserved for the implementation.
- `tests/test_base64.c` runs tests with standard C assertions.
- `build/<compiler>/<mode>/` holds generated files.

## Building on Linux

Install GNU Make and GCC or Clang with standard C development headers.
The sanitizer target also needs the selected compiler's ASan and UBSan runtimes.

| Command | Result |
| --- | --- |
| `make` | Build `build/gcc/release/b64` by default |
| `make run` | Build and run b64 |
| `make test` | Build and run the assertion test |
| `make debug` | Build b64 with debug symbols under `debug/` |
| `make sanitize` | Run tests with AddressSanitizer and UndefinedBehaviorSanitizer |
| `make clean` | Remove the build directory |

Append `CC=clang` to any build command to use Clang, for example
`make test CC=clang`. Make creates output directories as needed.
