# Lazy Read-Write Simulation

This subproject implements a concurrent file-management simulation in C. It models a simplified version of a busy system in which multiple users submit requests to read, write, or delete files while the system enforces concurrency limits and request timeout behavior.

## Overview

The program demonstrates how operating-system concepts such as multithreading, synchronization, and request scheduling can be applied to a practical scenario. Each request is processed as an independent event, and the system decides whether it can be accepted immediately, delayed, or canceled based on the current state of the file and the agreed tolerance time.

## Features

- support for READ, WRITE, and DELETE operations
- concurrency control for file access
- request timeout and cancellation handling
- event-based logging for accepted, completed, and canceled requests
- dynamic handling of user input through a request list

## Program Structure

The implementation uses two main data structures:

- User: stores the user ID, requested file, operation type, and request arrival time
- File: tracks the active read/write state of each file and controls access based on the concurrency rules

## How the Simulation Works

1. The program reads the initial system parameters:
   - read time
   - write time
   - delete time
   - number of files
   - concurrency limit
   - tolerance time

2. It then accepts a sequence of user requests in the format:

```text
user_id file operation arrival_time
```

3. Each request is processed according to the rules defined in the specification:
   - multiple readers may access a file concurrently
   - only one writer may access a file at a time
   - delete operations are allowed only when no read or write is in progress
   - requests that remain unprocessed beyond the tolerance window are canceled

## Compilation

Compile the program with a standard C compiler and POSIX thread support:

```bash
gcc -o lazy_read_write 1.c -lpthread
```

## Usage

Run the program and provide the input in the expected format:

```bash
./lazy_read_write
```

The program will print a chronological log of events such as request arrival, request acceptance, request completion, and cancellation.

## Example Input

```text
2 4 6
3 2 5
1 1 READ 0
2 2 WRITE 1
3 2 DELETE 2
4 1 WRITE 3
5 2 READ 4
STOP
```

## Example Output

```text
LAZY has woken up!

User 1 has made request for performing READ on file 1 at 0 seconds  [YELLOW]
LAZY has taken up the request of User 1 at 1 seconds  [PINK]
...
LAZY has no more pending requests and is going back to sleep!
```

## Summary

This simulation is designed to illustrate how concurrent systems can manage shared resources responsibly while maintaining fairness, responsiveness, and correctness under load.
