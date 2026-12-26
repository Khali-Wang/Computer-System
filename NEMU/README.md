# NEMU and kernel source changes

These 83 files are the changed or added C sources and headers from the IA-32 programming assignments. Their paths match the original NJU PA tree. The baseline in the course archive was `bc05695a4d8585916a5ae3f5d150651b14d5e9f7`.

| Path | Role |
| --- | --- |
| [nemu/src/cpu](nemu/src/cpu/) | CPU state and instruction execution |
| [nemu/src/memory](nemu/src/memory/) | Memory access and address translation |
| [nemu/src/monitor](nemu/src/monitor/) | Monitor and debugging tools |
| [kernel/src](kernel/src/) | Loader, memory, file system and interrupts |
| [include/config.h](include/config.h) | Enabled features in the archived configuration |

Use a clean copy of the matching course framework. Compare the three folders with your checkout before copying them into the PA root. For example, from this folder on Linux, run the following with your own checkout path.

```sh
pa=/path/to/pa_nju
cp -R include kernel nemu "$pa/"
git -C "$pa" diff --stat
```

Build and test inside that checkout. The starter framework, toolchain, test images, local submission configuration and original Git history are external to this repository.
