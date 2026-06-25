# Concurrency Projects

This directory contains the concurrency component of Mini Project 3. The work here focuses on building systems that can handle multiple requests efficiently while preserving correctness under contention.

## What is Included

The concurrency portion of the project is divided into two sub-projects:

1. Lazy Read-Write Simulation
   - A concurrent file-operation simulator that handles READ, WRITE, and DELETE requests from multiple users
   - Implements request scheduling, arrival delays, concurrency limits, and cancellation behavior
   - Located in [read_write](read_write)

2. Lazy Sort
   - A distributed-style sorting solution that dynamically selects between counting sort and merge sort based on input size
   - Designed to demonstrate efficient handling of larger datasets without unnecessary overhead
   - Located in [sort](sort)

## Design Goals

These programs are intended to showcase:

- safe coordination of multiple concurrent operations
- proper use of synchronization primitives such as threads, semaphores, and counters
- clear event-driven behavior for simulation and debugging
- a practical balance between efficiency and simplicity

## Project Structure

- [read_write](read_write): implementation of the lazy file manager simulation
- [sort](sort): implementation of the dynamic sorting system

## How to Use

1. Open the relevant subdirectory for the task you want to run.
2. Review the instructions in the subfolder README file.
3. Compile the corresponding C program using a standard C compiler with POSIX thread support.
4. Provide input according to the format described in the relevant README.

## Summary

The concurrency work in this repository emphasizes practical operating systems concepts such as scheduling, mutual exclusion, and scalable algorithm design. Together, these sub-projects provide a strong foundation for understanding how concurrent systems can remain both correct and efficient.
