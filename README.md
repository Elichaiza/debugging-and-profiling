# Debugging and profiling in C and C++

Small programs with real memory and threading bugs, the Valgrind reports that expose them, and the fixed versions side by side.

**Built with:** C, C++17, Valgrind (Memcheck, Helgrind, Callgrind), gcov, gprof, pthreads, doctest, GitHub Actions

**What it shows**

- Finding memory errors and leaks with Memcheck, and fixing them
- Finding a data race in a program that gives the right answer almost every time
- A thread-safe singleton and a guard that always unlocks its mutex
- An Eulerian circuit program, tested for correctness and measured with coverage and profiling tools

*Based on a university assignment in the Operating Systems course at Ariel University. This is a corrected and reworked version with tests.*

## How it works

```mermaid
flowchart LR
    A[Program with a bug] --> B[Valgrind]
    B --> C[Report: which line and why]
    C --> D[Fixed version]
    D --> B
    B --> E[0 errors]
```

| Program | Bug | Tool | Before | After |
| --- | --- | --- | --- | --- |
| `bugs/hello.c` | Uses a pointer before it has a value, and never frees memory | Memcheck | 47 errors, 86 bytes lost | 0 errors, no leaks |
| `bugs/race.c` | 20 threads add to one variable without a lock | Helgrind | 38 errors | 0 errors |

The exact numbers can change with the compiler and the Valgrind version.

In 2,000 runs of `race.c`, 1,974 printed the right answer, 2870, and 26 printed a wrong one. This is why such bugs are hard to find by running the program, and why a tool is needed.

## Technical details

### Parts

- **`bugs/`**: the two programs above, each with a `_fixed` version. The comments in the fixed files mark what changed.
- **`euler/`**: builds a random graph and finds an Eulerian circuit, a route that uses every edge exactly once and returns to its start. It uses Hierholzer's algorithm.
- **`singleton/`**: `Guard` locks a mutex when it is created and unlocks it when it goes out of scope. `Singleton` uses it to give a class one shared instance, even when many threads ask for it together.

### Run

You need `make`, GCC and Valgrind.

```
make            # the Eulerian circuit program with a sample graph
make test       # the tests
make memcheck   # hello.c before and after
make helgrind   # race.c before and after
make coverage   # which part of the graph code the tests run (gcov)
make profile    # time in each function (gprof)
make callgrind  # instructions in each function (Callgrind)
```

To choose the graph yourself: `./build/euler -v <vertices> -e <edges> -s <seed>`.

The tests check the circuits on 300 random graphs: each one has to use every edge exactly once.

### Limits

- Most random graphs have no Eulerian circuit, because every vertex needs an even number of edges.
- The singleton is never destroyed. It lives until the program ends.

[doctest](https://github.com/doctest/doctest) is included in `tests/doctest.h` under the MIT license.
