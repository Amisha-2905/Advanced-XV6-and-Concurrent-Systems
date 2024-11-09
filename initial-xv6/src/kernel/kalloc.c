// Physical memory allocator, for user processes,
// kernel stacks, page-table pages,
// and pipe buffers. Allocates whole 4096-byte pages.

#include "types.h"
#include "param.h"
#include "memlayout.h"
#include "spinlock.h"
#include "riscv.h"
#include "defs.h"
#define MAX_PAGES (PHYSTOP / PGSIZE)

void freerange(void *pa_start, void *pa_end);

extern char end[]; // first address after kernel.
                   // defined by kernel.ld.

struct run
{
  struct run *next;
};

struct
{
  struct spinlock lock;
  struct run *freelist;
} kmem;

// Added to implement COW - start
typedef struct page_info
{
  struct spinlock lock;
  int ref_count;
} page_info;

page_info page_references[MAX_PAGES];
// Added to implement COW - end

void kinit()
{
  initlock(&kmem.lock, "kmem");
  // Added to implement COW - start
  for (int i = 0; i < MAX_PAGES; i++)
  {
    initlock(&page_references[i].lock, "page_cow_ref");
    // page_references[i].ref_count = 0;
  }
  // Added to implement COW - end
  freerange(end, (void *)PHYSTOP);
}

void freerange(void *pa_start, void *pa_end)
{
  char *p;
  p = (char *)PGROUNDUP((uint64)pa_start);
  for (; p + PGSIZE <= (char *)pa_end; p += PGSIZE)
    kfree(p);
}

// Free the page of physical memory pointed at by pa,
// which normally should have been returned by a
// call to kalloc().  (The exception is when
// initializing the allocator; see kinit above.)
void kfree(void *pa)
{
  struct run *r;

  if (((uint64)pa % PGSIZE) != 0 || (char *)pa < end || (uint64)pa >= PHYSTOP)
    panic("kfree");
  // Added to implement COW - start
  uint64 index = (uint64)pa / PGSIZE;
  acquire(&page_references[index].lock);
  if (page_references[index].ref_count > 0)
  {
    page_references[index].ref_count--;
    release(&page_references[index].lock);
    return;
  }
  else if (page_references[index].ref_count == 0)
  {
    release(&page_references[index].lock);
  }
  else
  {
    release(&page_references[index].lock);
    panic("Error: kfree");
  }
  // Added to implement COW - end
  // Fill with junk to catch dangling refs.
  memset(pa, 1, PGSIZE);

  r = (struct run *)pa;

  acquire(&kmem.lock);
  r->next = kmem.freelist;
  kmem.freelist = r;
  release(&kmem.lock);
}

// Allocate one 4096-byte page of physical memory.
// Returns a pointer that the kernel can use.
// Returns 0 if the memory cannot be allocated.
void *
kalloc(void)
{
  struct run *r;

  acquire(&kmem.lock);
  r = kmem.freelist;
  if (r)
  {
    // Added to implement COW - start
    uint64 i = (uint64)r / PGSIZE;
    page_references[i].ref_count = 0;
    // Added to implement COW - end
    kmem.freelist = r->next;
  }
  release(&kmem.lock);

  if (r)
    memset((char *)r, 5, PGSIZE); // fill with junk
  return (void *)r;
}

// Added to implement COW - start
int map_shared_page(pagetable_t pagetable, int permissions, uint64 va, uint64 pa)
{
  int perm = permissions | PTE_COW;
  if (mappages(pagetable, va, PGSIZE, pa, perm) < 0)
  {
    return -1;
  }
  acquire(&page_references[pa / PGSIZE].lock);
  page_references[pa / PGSIZE].ref_count++;
  release(&page_references[pa / PGSIZE].lock);
  return 0;
}
// Added to implement COW - end