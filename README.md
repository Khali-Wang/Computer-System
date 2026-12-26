# Computer System

Course projects from gates and datapaths to an IA-32 emulator, operating systems and accelerator kernels.

| Project | What to look at | How to try it |
| --- | --- | --- |
| [Digital logic](Digital-Logic/) | Combinational and sequential circuits, ALU and single-cycle CPU | Open [lab6.circ](Digital-Logic/CPU/lab6.circ) in Logisim |
| [NEMU](NEMU/) | Instruction execution, memory, monitor and kernel changes | Apply the changed sources to the matching PA framework |
| [Operating systems](Operating-System/) | Shell, system calls, copy-on-write, pthreads and FAT32 | Build three programs on Linux or inspect the kernel patches |
| [Ascend C](AscendC/) | Swish, elementwise squared error and matrix multiplication | Use the matching CANN toolkit and operator projects |

## Quick start

From this repository on Linux or WSL, use a C compiler with pthreads and GNU Make.

```sh
cd Operating-System
make
./build/life 1 Lab4-Parallel-Game-of-Life/blinker.txt
```

The three live cells in the middle row should turn into a vertical line. Run with two steps to recover the original board.
