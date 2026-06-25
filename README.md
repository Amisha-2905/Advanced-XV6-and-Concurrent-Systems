# Mini Project 3: Advanced xv6 and Concurrency

This repository contains the implementation work for Mini Project 3, completed as part of the OSN Monsoon 2024 coursework. The project is divided into two major components:

- an xv6 operating system extension focused on implementing Copy-on-Write (COW) fork behavior
- a concurrency-based programming component involving concurrent file handling and distributed sorting

## Project Overview

### 1. xv6: Copy-on-Write Fork
The xv6 portion of the project focuses on making process creation more memory-efficient. Instead of duplicating the entire address space immediately during a fork, the system shares pages between the parent and child process and creates private copies only when a write occurs.

This work is implemented in the [initial-xv6](initial-xv6) directory and is documented in detail in [initial-xv6/README.md](initial-xv6/README.md).

### 2. Concurrency: Lazy File Management and Sorting
The concurrency component explores how concurrent requests can be handled safely and efficiently. It includes two sub-projects:

- a simulated file management system for READ, WRITE, and DELETE operations under concurrency constraints
- a dynamic sorting system that switches between count sort and merge sort based on input size

These implementations are contained in the [concurrency](concurrency) directory and are documented in [concurrency/README.md](concurrency/README.md).

## Repository Structure

- [initial-xv6](initial-xv6): xv6 kernel changes for COW fork support
- [concurrency](concurrency): concurrency-based programs and simulations
  - [concurrency/read_write](concurrency/read_write): lazy read-write request simulation
  - [concurrency/sort](concurrency/sort): distributed sorting implementation
- [Specifications.md](Specifications.md): full project specification and grading requirements

## Objectives

This project aims to demonstrate:

- efficient memory management in an operating system kernel
- safe handling of concurrent access to shared resources
- practical use of threading, synchronization, and scheduling concepts
- clear documentation and structured implementation for academic submission

## Getting Started

1. Review the project specification in [Specifications.md](Specifications.md).
2. Explore the xv6 implementation in [initial-xv6](initial-xv6).
3. Study the concurrency implementations in [concurrency](concurrency).
4. Compile and run the relevant programs according to the instructions in the corresponding subdirectory README files.

## Notes

The repository is intended for educational use and follows the requirements laid out in the official project specification. The documentation in this repository is designed to make the overall project structure easy to understand and navigate.
