# Operating systems labs

Run `make` here on Linux to build Labs 1, 4 and 5 in `build/`.

| Lab | Implementation | Run or inspect |
| --- | --- | --- |
| 1 | [Command shell](Lab1-Shell/esh.c) | `./build/esh` |
| 2 | [System call tracing](Lab2-System-Calls/changes.patch) | Kernel dispatch, process state and a user tracing command |
| 3 | [Copy-on-write](Lab3-Copy-On-Write/changes.patch) | Page references, traps and virtual memory changes |
| 4 | [Parallel Game of Life](Lab4-Parallel-Game-of-Life/) | `./build/life 2 Lab4-Parallel-Game-of-Life/blinker.txt` |
| 5 | [FAT32](Lab5-FAT32/) | The sample harness expects a local `fat32.img` in its working directory. Inspect the fixture paths in [main.c](Lab5-FAT32/main.c) before running. |

## Kernel labs

Each patch applies to a separate revision of the NJU `os-lab-2024fall` framework. Access to the matching course checkout and the RISC-V toolchain is required. Use a clean copy for each lab.

| Patch directory | Base commit |
| --- | --- |
| `Lab2-System-Calls` | `4ad3c07a1961fb1507af4ca4156f7aa437902dea` |
| `Lab3-Copy-On-Write` | `05e5eb942d0392772fa6bc733814ed3251b0dfb9` |

For Lab 2, from this directory on Linux, use the following commands with your checkout path.

```sh
lab=/path/to/lab2-checkout
git -C "$lab" rev-parse HEAD
git -C "$lab" apply --check "$PWD/Lab2-System-Calls/changes.patch"
git -C "$lab" apply "$PWD/Lab2-System-Calls/changes.patch"
```

For Lab 3, switch to its own checkout and patch path. The patches cover the kernel and user sources. Use the framework's build configuration and follow its instructions to register user programs and run tests. Each patch directory includes the upstream license.
