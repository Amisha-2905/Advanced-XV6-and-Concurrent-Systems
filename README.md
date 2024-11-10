[![Review Assignment Due Date](https://classroom.github.com/assets/deadline-readme-button-22041afd0340ce965d47ae6ef1cefeee28c7c493a6346c4f15d667ab976d596c.svg)](https://classroom.github.com/a/k72s6R8f)
# LAZY™ Corp
OSN Monsoon 2024 mini project 3

## Some pointers
- main xv6 source code is present inside `initial_xv6/src` directory. This is where you will be making all the additions/modifications necessary for the xv6 part of the Mini Project. 
- work inside the `concurrency/` directory for the concurrency part of the Mini Project.

- You are free to delete these instructions and add your report before submitting. 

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
