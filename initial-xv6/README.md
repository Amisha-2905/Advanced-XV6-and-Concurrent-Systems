# Copy-on-Write (COW) Memory Management for xv6

This project extends the xv6 operating system with support for **Copy-on-Write (COW)** memory management. The main goal of the project is to enable efficient memory sharing between processes, reducing memory usage by allowing multiple processes to share the same physical pages until a write operation is performed.

## Features

- **Copy-on-Write (COW) Pages**: Shared pages are marked as COW, allowing them to be duplicated only when modified by a process.
- **Reference Counting**: Each physical page's reference count is tracked, enabling safe deallocation when no processes are using the page.
- **Concurrency Control**: `spinlocks` are used to manage concurrent access to page reference counts, ensuring safe memory management in a multi-process environment.
- **Page Fault Counters**: Track page fault counts both per process and system-wide, providing insights into memory access patterns.

## Implementation Details

### New Definitions and Global Variables

- **COW Page Table Entry Flag (`PTE_COW`)**:
  - Defined in `riscv.h`:
    ```c
    #define PTE_COW (1L << 5)
    ```
  - This flag marks pages as Copy-on-Write, allowing them to be shared between processes until a write occurs. Pages with `PTE_COW` are duplicated on write access to provide each process with a private copy.

- **`page_info` Structure**:
  ```c
  typedef struct page_info {
      struct spinlock lock;
      int ref_count;
  } page_info;
  ```
- **`page_references` Array**:
  ``` c
  page_info page_references[MAX_PAGES];
  ```
  - `page_references` is a global array where each element corresponds to a physical page in memory. This array allows efficient tracking and management of reference counts for each page.
  
### Modified Functions
- `kinit()`:
  - Initializes the `page_references` array, setting up a `spinlock` for each page and initializing reference counts to zero.
- `kalloc()`:
  - Allocates a page of memory and initializes its reference count to zero. This function is used whenever a new page is needed by the kernel or a user process.
- `kfree()`:
  - Frees a page of memory only if its `ref_count` is zero.
  - If a page is still referenced by other processes (`ref_count > 0`), it decrements the reference count without freeing the physical page.
  - This approach ensures that shared pages are not prematurely freed, preventing segmentation faults and memory errors.

### Updated `uvmcopy` Function for COW
The `uvmcopy` function has been modified to support Copy-on-Write. Instead of immediately copying pages from the parent to the child, `uvmcopy` now:

1. Marks each page as Copy-on-Write by setting the `PTE_COW` flag and clearing the `PTE_W` (write) flag.
2. Uses `map_shared_page` to increment the `ref_count` of each shared page, ensuring both processes can access the shared page until a write occurs.
3. Cleans up on error by calling `uvmunmap` to unmap any pages already mapped in the `new` page table.

This modification allows both parent and child processes to share pages efficiently, reducing memory usage by deferring duplication until a write occurs.

### Updated `copyout` Function for COW
The `copyout` function is modified to handle Copy-on-Write for user pages. When `copyout` writes data to a user address:

1. It checks if the target page has the `PTE_COW` flag set.
2. If `PTE_COW` is set, `copyout` calls `cow_duplicate_page` to create a private copy of the page for the writing process.
This prevents modifications to shared pages, allowing each process to maintain its own private version of the page.

### New Helper Function: `cow_duplicate_page`
The `cow_duplicate_page` function in `vm.c` is responsible for duplicating a page when a COW page is written to:

1. **Allocate a New Page:** It allocates a new physical page with `kalloc`.
2. **Copy Data:** Copies the contents from the old (shared) page to the new page using `memmove`.
3. **Update PTE:** Updates the PTE to point to the new page, clearing the PTE_COW flag and setting PTE_W to allow the process to write to its private page.
3. **Free the Old Page:** Frees the original shared page by decrementing its `ref_count`.

This function ensures that each process can write to its own private page without affecting other processes.

### Updated `usertrap` Function for COW Page Fault Handling
The `usertrap` function has been modified to handle specific page faults caused by COW operations. These modifications allow `usertrap` to detect when a process attempts to access a COW page and to duplicate the page if necessary.

- **Read Fault Handling (`r_scause == 13`):**

  - If a page fault occurs due to an illegal read (i.e., r_scause == 13), usertrap checks if the faulting page has the PTE_COW flag set.
  - If PTE_COW is set, it calls cow_duplicate_page to create a private copy of the page for the faulting process.

- **Write Fault Handling (`r_scause == 15`):**

  - For an illegal write fault (i.e., r_scause == 15), usertrap also checks for the PTE_COW flag.
  - If the page is COW, it duplicates the page for the faulting process to prevent shared pages from being modified.
 
- **Error Logging and Page Fault Counting:**

  - `usertrap` logs errors and increments the `page_fault_count` for each process and the system-wide `total_page_fault_count` for every page fault. This provides metrics for analyzing COW performance.

## Usage
1. **Initialize Reference Counting:** `kinit` sets up the `page_references` array and prepares pages for COW tracking.
2. **Allocate Shared Pages:** Use `map_shared_page` to map pages with the COW permission.
3. **Handle COW Page Faults:** When a process attempts to write to a COW page, duplicate the page to provide the process with a private copy, decrementing the original page’s `ref_count`.

## Example Scenarios
- **Forking a Process:** After a fork, both the parent and child processes share memory pages. Pages are marked as COW and have their `ref_count` incremented.
- **Writing to a Shared Page:** When a process writes to a COW page, the page fault handler duplicates the page for the writing process. The original page’s `ref_count` is decremented, and the new page is assigned to the process.

Taken help from ChatGPT: https://chatgpt.com/share/6730bda1-989c-8011-af43-cd83c27b9a7b

## Files Modified
- `kalloc.c`: Added the `page_info` structure, `page_references` array, and updated `kalloc`, `kfree`, and `map_shared_page` to manage COW and reference counting.
- `riscv.h`: Added the `PTE_COW` flag for marking pages as Copy-on-Write.
- `trap.c` **(usertrap)**: Modified `usertrap` to handle specific page faults for COW pages by duplicating them as needed.
- `vm.c`: Added `cow_duplicate_page` to handle the duplication of COW pages when a write occurs.
