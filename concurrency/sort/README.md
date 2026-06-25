# Lazy Sort

This subproject implements a dynamic sorting system that adapts its strategy according to the size of the input dataset. The design follows the project requirement of using a lightweight approach for smaller inputs and a more scalable approach for larger ones.

## Overview

The program handles a list of files described by a name, an identifier, and a timestamp. It reads the input, selects the required sorting column, and then applies the appropriate algorithm based on the number of files.

## Sorting Strategy

The implementation switches between two approaches:

- Count Sort for smaller datasets (up to 42 files)
- Merge Sort for larger datasets (more than 42 files)

This strategy keeps the solution simple and efficient when the input is small while still providing a robust method for larger workloads.

## Input Format

The program reads:

1. an integer indicating the number of files
2. one line per file in the format:

```text
name id timestamp
```

3. a final line specifying the sorting column:
   - Name
   - ID
   - Timestamp

## Example Input

```text
5
fileA.txt 101 2023-10-01T14:30:00
fileB.txt 102 2023-10-01T12:15:00
fileC.txt 103 2023-09-29T09:45:00
fileD.txt 104 2023-10-02T17:05:00
fileE.txt 105 2023-09-30T10:20:00
ID
```

## Output Format

The program prints:

1. the name of the sorting column on the first line
2. the sorted file entries, one per line, in the same format as the input

## Compilation

Compile the program with a standard C compiler:

```bash
gcc 1.c -o lazy_sort
```

## Usage

Run the executable and provide the input as specified:

```bash
./lazy_sort
```

## Summary

This project demonstrates how a sorting solution can be designed to balance simplicity and scalability by choosing different algorithms depending on the size of the dataset.
