# CS 143A: Operating Systems

My coursework for CS 143A (Principles of Operating Systems).

## Contents

| Folder | Description |
| --- | --- |
| `hw1/` | Hello world in C and a first Makefile |
| `hw2/` | A simple Unix shell (`sh143A.c`) |
| `hw3/`, `hw3_os/` | Loading and running an ELF binary |
| `hw4/`, `hw4_os/` | A small x86 kernel booted with GRUB, with page tables |
| `xv6-public/` | MIT's xv6 teaching operating system |

## Building

Most folders have a `Makefile`, so you can build with `make`. The `hw3` and `hw4` code targets 32-bit x86 (`-m32`) and needs a Linux toolchain. The `hw4` kernel also needs `nasm`, `grub-mkrescue` and QEMU.
