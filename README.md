[![Review Assignment Due Date](https://classroom.github.com/assets/deadline-readme-button-22041afd0340ce965d47ae6ef1cefeee28c7c493a6346c4f15d667ab976d596c.svg)](https://classroom.github.com/a/k72s6R8f)
# LAZY™ Corp
OSN Monsoon 2024 mini project 3

## Some pointers
- main xv6 source code is present inside `initial_xv6/src` directory. This is where you will be making all the additions/modifications necessary for the xv6 part of the Mini Project. 
- work inside the `concurrency/` directory for the concurrency part of the Mini Project.

- You are free to delete these instructions and add your report before submitting.

## Part 1: Distributed Sorting System Performance
### Implementation Analysis:
- This sorting system implements two main sorting algorithms: Distributed Count Sort and Distributed Merge Sort. Each algorithm is used based on the number of files to be sorted and the chosen sorting field (ID, Name, or Timestamp).

**Distributed Merge Sort**<br>
For larger datasets, Distributed Merge Sort is used. In this implementation, recursive sorting tasks are divided across multiple threads, each responsible for sorting a specific portion of the data. A thread is created for each recursive merge operation.
- Pros:
  - Efficient Parallelization: By creating threads for each merge operation, the workload is balanced across threads, reducing the time needed for each recursive merge step.
  - Memory Efficiency for Large Files: Merge sort is a stable sorting method for linked data, making it efficient when handling large files.

- Cons:
  - High Thread Overhead: Each merge operation creates a thread, which may become costly for extremely large datasets due to context-switching overhead.

**Distributed Count Sort**<br>
Distributed Count Sort is used for sorting smaller datasets. The main sorting process for ID-based sorting uses a counting array for direct index-based sorting, while Name and Timestamp fields use character-based counting sort, iterating from the least significant to most significant character.
- Pros:
  - Highly Efficient for Small Data: Count sort provides linear time complexity for small datasets, making it very fast for small file counts.
  - Low Memory Overhead for Small Datasets: It requires minimal additional memory for small datasets, making it very memory-efficient.
- Cons:
  - Limited by Data Range: Counting sort’s efficiency depends on having a limited range of values. Sorting by IDs works well with a small range, but sorting strings requires more memory for ASCII-range counting arrays.
  - Complex Parallelization: The character-based counting sort for Name and Timestamp is more challenging to parallelize, especially for long strings, making it harder to scale.


### Execution Time Analysis:

- Distributed Count Sort scales linearly, making it fast for small datasets (O(n)), but performance decreases for large datasets, especially for strings.
- Distributed Merge Sort scales well with larger datasets (O(nlogn)), as the efficiency of merging and thread overhead management improves with increased file counts.

### Memory Usage Overview:
- Distributed Count Sort:
  - Small Data: Requires minimal memory, primarily for the counting array.
  - Large Data: Memory usage increases due to larger counting arrays, especially for sorting Name or Timestamp fields (which use 256 indices for ASCII values). For large datasets, this can consume significant memory.
- Distributed Merge Sort:
  - Small Data: Memory usage is slightly higher than Count Sort due to the additional space for merging.
  - Large Data: Memory usage remains consistent as merge sort works in place, requiring memory only for storing sorted segments and merging. Memory usage grows linearly with file count, making it suitable for large datasets.

### Summary:
- **Distributed Count Sort**: Best suited for smaller datasets with a limited range of data. It is very efficient for ID sorting due to the limited numeric range. However, it requires significant memory when sorting Name or Timestamp fields for large datasets due to the ASCII-based count array.
- **Distributed Merge Sort**: Preferred for large datasets as it scales more efficiently with increased file count. Its divide-and-conquer approach and in-place sorting provide consistent memory usage and execution time, making it a stable choice for larger datasets.

## Part 2 - Copy-On-Write (COW) Fork Performance Analysis
### Page Fault Frequency:
Record the frequency of page faults during the operation of the COW fork. Test it with processes that read only, as well as those that modify memory.
- A test1 file was created to test the frequency of page faults. The results are as follows:
  ```bash
  $ test1
    Starting COW Fork Tests
    Read-Only Test
    Read-only child process: Page faults = 0
    Read-only test completed
    Modify Memory Test
    Modify memory child process: Page faults = 2
    Modify memory test completed
    COW Fork Tests Completed
  ```
### Brief Analysis:
Discuss the benefits of COW fork in terms of efficiency and memory conservation and provide a few sentences on any areas where COW could be further optimized.
- **Benefits of Copy-on-Write (COW) Fork:**

  1. COW **saves memory** by allowing the parent and child processes to share the same pages initially, only creating copies when modifications occur.
     
  2. COW **makes forking faster** since it avoids duplicating memory immediately. Pages are only copied when a write happens.


- **Areas for Optimization:**

  1. **Page Fault Handling**: Optimizing how page faults trigger copying could reduce delays when modifying memory.
     
  2. **Predictive Copying**: Anticipating which pages will be modified and copying them in advance could improve performance.

  3. **Selective COW**: Using COW only for certain types of memory (e.g., heap, stack) could further optimize memory usage.
