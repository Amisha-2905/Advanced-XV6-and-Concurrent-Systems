# Concurrent File Operation System

This project implements a concurrent file operation system in C using multithreading, semaphores, and counters to manage file access requests. The program handles multiple users who perform operations (read, write, delete) on a set of files. Each file enforces concurrency limits and controls on access for multiple users, as well as a tolerance time limit, after which a user’s request will be canceled if not processed.

## Features

- **Concurrency Control:** Limits the number of concurrent read/write operations on each file.
- **Request Handling:** Supports `READ`, `WRITE`, and `DELETE` operations.
- **Tolerance Time:** Users can cancel their requests if they wait beyond the specified tolerance time.
- **Dynamic Memory Management:** Automatically resizes the request buffer as needed.
- **Input Validation:** Ensures the user ID is a valid integer.

## Program Structure
The program consists of two main structs:
- **User:** Holds information about the user's ID, requested file, operation type, and arrival time.
- **File:** Manages access semaphores (read_count, write_count), counters (read_counter, write_counter), and a flag to indicate the file's existence.

## How It Works
1. **Multithreading:** Each user request is handled by a separate thread, allowing concurrent processing of requests.
2. **Semaphore Control:** Semaphores control access to each file, enforcing read-write concurrency limits.
3. **Tolerance Handling:** If a request is not serviced within the specified tolerance time, it is automatically canceled.

## Requirements

- C compiler (GCC recommended)
- POSIX threads library
- POSIX semaphore library

## Compilation

To compile the program, use the following command:

```bash
gcc -o file_operations file_operations.c -lpthread
```

## Usage
1. **Run the program:** Execute the compiled program:
   
```bash
./file_operations
```
2. Provide Initial Settings: The program expects several initial integer inputs for setup:

- **Read time (`r`):** Time (in seconds) to perform a read operation.
- **Write time (`w`):** Time (in seconds) to perform a write operation.
- **Delete time (`d`):** Time (in seconds) to perform a delete operation.
- **Number of files (`num_files`):** Total files to be managed.
- **Concurrency limit (`concurrency`):** Maximum concurrent operations on each file.
- **Tolerance (`tolerance`):** Maximum time (in seconds) a user is willing to wait.

3. **Enter Requests:** Input user requests in the format:
```text
user_id file operation arrival_time
```
- **user_id:** The integer ID of the user.
- **file:** The file number the user wants to access.
- **operation:** The type of operation: `READ`, `WRITE`, or `DELETE`.
- **arrival_time:** Time in seconds after which the user initiates the request.

4. Stop the Program: To end the input phase, type `STOP`.
### Example Input Sequence
```plaintext
2 4 6
3 2 5
1 1 READ 0
2 2 WRITE 1
3 2 DELETE 2
4 1 WRITE 3
5 2 READ 4
STOP
```
### Expected Output
```plaintext
LAZY has woken up!

User 1 has made request for performing READ on file 1 at 0 seconds  [YELLOW]
LAZY has taken up the request of User 1 at 1 seconds  [PINK]

User 2 has made request for performing WRITE on file 2 at 1 seconds  [YELLOW]
LAZY has taken up the request of User 2 at 2 seconds  [PINK]

User 3 has made request for performing DELETE on file 2 at 2 seconds  [YELLOW]

The request for User 1 was completed at 3 seconds  [GREEN]

User 4 has made request for performing WRITE on file 1 at 3 seconds  [YELLOW]

LAZY has taken up the request of User 4 at 4 seconds  [PINK]

User 5 has made request for performing READ on file 2 at 4 seconds  [YELLOW]

LAZY has taken up the request of User 5 at 5 seconds.  [PINK]

The request for User 2 was completed at 6 seconds.  [GREEN]

The request for User 5 was completed at 7 seconds. [GREEN]

User 3 canceled the request due to no response at 7 seconds. [RED]

The request for User 4 was completed at 8 seconds. [GREEN]

LAZY has no more pending requests and is going back to sleep!
```
The program will print logs showing each user’s actions and results. For example:

- **Request initiation:** Logs when each user makes a request.
- **Accepted requests:** Logs when the system accepts a request.
- **Completed requests:** Logs when each request is completed.
- **Canceled requests:** Logs when requests are canceled due to exceeding the tolerance time.

## Code Explanation
### Main Functions
- **main:** Initializes the system, captures user inputs, and spawns threads to handle each user request.
- **handle_request:** The main thread function that manages requests based on operation type (READ, WRITE, DELETE) with concurrency checks and tolerance handling.
- **is_integer:** Helper function to validate if a string is a valid integer.
## Key Components
- **Semaphores (sem_t):** Used to manage read and write access to files, enforcing concurrency limits.
- **Counters (read_counter, write_counter):** Track the number of active read/write operations.
- **Dynamic Request Buffer:** Automatically expands the request list as more user requests are added.

## Error Handling
The program includes several error-handling mechanisms:

- Checks for valid integer input.
- Memory allocation checks and dynamic resizing of the request buffer.
- Tolerance handling to cancel requests that are not serviced in time.

## License
This project is open-source and available under the MIT License.
