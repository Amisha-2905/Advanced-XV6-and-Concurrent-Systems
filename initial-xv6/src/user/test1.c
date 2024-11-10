// Added to count number of page faults for COW - start
#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

void print(const char *s)
{
    write(1, s, strlen(s));
}

void readonly_test(void)
{
    int pid;

    print("Read-Only Test\n");

    pid = fork();
    if (pid < 0)
    {
        print("fork failed\n");
        exit(1);
    }

    if (pid == 0)
    {
        // Child process: only read from memory
        (void)*(int *)0x1000; // Example address, cast to void to indicate unused result
        printf("Read-only child process: Page faults = %d\n", get_page_fault_count());
        exit(0);
    }
    else
    {
        // Parent process waits for child to finish
        wait(0);
        print("Read-only test completed\n");
    }
}

void modify_memory_test(void)
{
    int pid;

    print("Modify Memory Test\n");

    pid = fork();
    if (pid < 0)
    {
        print("fork failed\n");
        exit(1);
    }

    if (pid == 0)
    {
        // Child process: modify memory
        *(int *)0x1000 = 1234; // Example address to trigger COW
        printf("Modify memory child process: Page faults = %d\n", get_page_fault_count());
        exit(0);
    }
    else
    {
        // Parent process waits for child to finish
        wait(0);
        print("Modify memory test completed\n");
    }
}

void forktest(void)
{
    print("Starting COW Fork Tests\n");

    readonly_test();
    reset_page_fault_count();

    modify_memory_test();
    reset_page_fault_count();

    print("COW Fork Tests Completed\n");
}

int main(void)
{
    forktest();
    exit(0);
}
// Added to count number of page faults for COW - start