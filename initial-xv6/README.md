# xv6 Extension: Copy-on-Write Fork

This directory contains the xv6 portion of Mini Project 3. The goal of this work is to extend the operating system so that process creation becomes more memory-efficient through Copy-on-Write (COW) behavior.

## Project Goal

In a standard fork operation, the child process receives a complete copy of the parent’s memory. In this implementation, both processes initially share the same physical pages, and private copies are created only when a write occurs. This approach reduces memory overhead and improves the efficiency of fork-based process creation.

## Key Concepts

The implementation introduces several core ideas:

- Copy-on-Write page handling using a dedicated page-table flag
- Reference counting for shared physical pages
- Safe page allocation and deallocation in the kernel
- Page-fault handling to detect write access to shared pages and duplicate them on demand

## Main Implementation Areas

The COW functionality is implemented across the xv6 kernel sources, especially in:

- [src/kernel/vm.c](src/kernel/vm.c): logic for mapping and duplicating shared pages
- [src/kernel/trap.c](src/kernel/trap.c): handling of page faults related to COW access
- [src/kernel/kalloc.c](src/kernel/kalloc.c): page allocation and reference tracking
- [src/kernel/riscv.h](src/kernel/riscv.h): definition of the COW page-table flag

## Expected Behavior

When a process forks:

1. the parent and child share the same memory pages initially
2. the pages are marked so that they cannot be modified directly by either process
3. if either process attempts to write, the kernel creates a private copy for that process

This design reduces memory consumption while preserving correct process isolation.

## Building and Running

To build and run the xv6 kernel:

1. Navigate to the xv6 source directory:
   ```bash
   cd initial-xv6/src
   ```
2. Build the kernel:
   ```bash
   make
   ```
3. Start xv6 in QEMU:
   ```bash
   make qemu
   ```

## Summary

This part of the project demonstrates how an operating system can support efficient process creation by deferring memory duplication until it is truly necessary. The implementation is intended to be both practical and educational, reflecting the requirements described in [../Specifications.md](../Specifications.md).
