# LAZY Sort
Welcome, LAZY Corp Team Member!

This repository contains the LAZY Sort program, a dynamic, distributed sorting solution designed to align with LAZY Corp's core philosophy: achieving efficient results with minimal effort. The goal is to manage and sort files in a lazy yet effective way.

## Overview
Our system deals with a large number of files, accumulating rapidly. LAZY Sort dynamically chooses between two sorting algorithms based on the file count:

1. **Distributed Count Sort** for smaller datasets, where simplicity and efficiency are key.
2. **Distributed Merge Sort** for larger datasets, which offers a robust solution to handle heavier loads.

This approach ensures that resources are used only when necessary, maintaining a "lazy" allocation of computational power in line with LAZY Corp’s standards.

## Task Requirements
1. **Lazy Sorting Strategy:**

   - Distributed Count Sort: If the file count is below a threshold (42 files), use a straightforward, parallelized counting sort.
   - Distributed Merge Sort: For larger datasets (more than 42 files), implement a distributed, parallel merge sort.

2. **Distributed Implementation:**

   - This program simulates a distributed system by using multithreading. Sorting tasks are divided across threads, with each thread responsible for sorting different parts of the dataset or different character positions.

3. **Lazy Allocation:**

   - Threads are created only when needed, ensuring that resources are used sparingly.

## Specifications
### Input Format
- The input begins with an integer specifying the total number of files.

- Each file is listed on a separate line with the following format:
    ```bash
    name id timestamp
    ```

  - **name:** A string up to 128 characters.
  - **id:** An integer identifier.
  - **timestamp:** A date-time string in ISO 8601 format (YYYY-MM-DDTHH:MM).

- The final line specifies the column to be used for sorting (one of `"Name"`, `"ID"`, or `"Timestamp"`).

#### Example Input
```yaml
5
fileA.txt 101 2023-10-01T14:30:00
fileB.txt 102 2023-10-01T12:15:00
fileC.txt 103 2023-09-29T09:45:00
fileD.txt 104 2023-10-02T17:05:00
fileE.txt 105 2023-09-30T10:20:00
ID
```

### Output Format
The output consists of:
1. The name of the sorting column used, on the first line.
2. The sorted list of files, each on a new line, formatted as:
   ```bash
   name id timestamp
    ```
    with each attribute separated by a space.

#### Example Output
For sorting by `ID`:

```yaml
ID
fileA.txt 101 2023-10-01T14:30:00
fileB.txt 102 2023-10-01T12:15:00
fileC.txt 103 2023-09-29T09:45:00
fileD.txt 104 2023-10-02T17:05:00
fileE.txt 105 2023-09-30T10:20:00
```

## Sorting Criteria
- **Distributed Count Sort** is used if the file count is below 42. It is a lightweight, character-by-character counting sort implemented with multithreading.
- **Distributed Merge Sort** is used if the file count exceeds 42. It is implemented in parallel using a divide-and-conquer approach to handle large datasets efficiently.
  
## Code Details
### Key Components
1. Parallel Count Sort (`counting_sort_name_parallel`, `counting_sort_timestamp_parallel`):

   - For smaller datasets, each thread handles sorting by a specific character position for names or timestamps, ensuring that only necessary resources are utilized.

2. Parallel Merge Sort (`parallel_merge_sort`):

   - For larger datasets, threads divide and conquer by recursively splitting and merging the file array, providing robust handling of larger datasets.

3. Sorting Column Selection:

   - The program dynamically selects the sorting column (`Name`, `ID`, or `Timestamp`) and applies the appropriate sorting algorithm based on the file count.

### Code Structure
1. **Data Structures:**

   - `file`: Struct representing each file with `name`, `id`, and `timestamp`.
   - `sort_data`, `count_data`, and `thread_data`: Structs for managing thread arguments and state.

2. **Main Functionality:**

   - The program reads the input, determines the sorting column and count, and applies the appropriate sorting strategy.
   - Results are output with the sorted files in the requested format.

## Running the Program
1. Compile the code using a C compiler:

```bash
gcc 1.c -o lazy_sort
```

2. Run the compiled program and provide input as specified:

```bash
./lazy_sort
```
