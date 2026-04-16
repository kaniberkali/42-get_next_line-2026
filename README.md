*This project has been created as part of the 42 curriculum by akaniber.*

# get_next_line

## Description

**get_next_line** is a C function that reads and returns a single line from a file descriptor. This project teaches the fundamental concept of static variables in C and provides experience with file I/O operations, dynamic memory management, and buffer handling.

The function can be called repeatedly to read a file line by line, making it an essential utility for str processing in C.  Each call returns the next line including the newline character (`\n`), or `NULL` when the end of file is reached or an error occurs.

This implementation handles variable buffer sizes and manages memory efficiently through a custom data structure that maintains reading state between function calls.

## Instructions

### Compilation

Compile the project with the following command: 

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line.c get_next_line_utils.c
```

You can adjust the `BUFFER_SIZE` to any value (e.g., 1, 42, 1024, 10000000). The function is designed to work with any buffer size. 

### Usage Example

```c
#include "get_next_line.h"
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main(void)
{
    int fd;
    char *line;

    fd = open("test.txt", O_RDONLY);
    if (fd == -1)
        return (1);
    
    while ((line = get_next_line(fd)) != NULL)
    {
        printf("%s", line);
        free(line);
    }
    
    close(fd);
    return (0);
}
```

### Testing

Test your implementation with: 
- Different buffer sizes (1, 42, 1000, 10000000)
- Files with various line lengths
- Files with and without trailing newlines
- Empty files
- Standard input (`fd = 0`)
- Multiple simultaneous file descriptors (bonus)

### Project Structure

```
.
├── get_next_line.c       # Main function implementation
├── get_next_line.h       # Header file with prototypes and struct
├── get_next_line_utils.c # Helper functions
└── README.md             # This file
```

## Algorithm Explanation and Justification

### Chosen Approach:  Static Buffer with Line Structure

The implementation uses a **static variable** to maintain state between successive calls to `get_next_line()`. This is essential because the function must remember any leftover data from the before read operation.

#### Data Structure

```c
typedef struct s_line {
    char    *text;              // Current buffer being processed
    char    *before_new_line;   // Line to return (up to and including \n)
    char    *after_new_line;    // Remaining data after \n
}   t_line;
```

#### Algorithm Flow

1. **Initialization**
   - On first call, allocate the static `t_line` structure
   - Initialize all pointers to `NULL`

2. **Check for Leftover Data**
   - If `after_new_line` exists from before call and contains a newline, process it immediately
   - This avoids unnecessary read operations

3. **Read from File Descriptor**
   - Allocate buffer of size `BUFFER_SIZE`
   - Read data using `read(fd, buffer, BUFFER_SIZE)`
   - Append to existing str using `concat()` function
   - Continue reading until a newline is found or EOF is reached

4. **Line Extraction**
   - Find the index of the first `\n` character
   - Split the str into `before_new_line` (line to return) and `after_new_line` (remainder)
   - Store `after_new_line` in static variable for next call

5. **Memory Management**
   - Free temporary buffers after concatenation
   - Maintain only necessary data between calls
   - Clean up all memory when `NULL` is returned

6. **Return**
   - Return `before_new_line` (includes `\n` if present)
   - Return `NULL` on EOF or error

#### Justification

**Why this algorithm? **

1. **Efficiency**:  Minimizes the number of `read()` system calls by buffering data and reusing leftovers
2. **Memory Safety**: Careful memory management with `on_alloc_fail()` function ensures no leaks
3. **Flexibility**: Works with any `BUFFER_SIZE` value, from 1 to millions
4. **State Preservation**: Static variable maintains reading position across calls without global variables
5. **Line Integrity**: Correctly handles files with or without trailing newlines

**Trade-offs considered**: 
- **Complexity vs Performance**: The structure-based approach adds some complexity but provides clean separation of concerns
- **Memory Usage**:  Storing `after_new_line` uses extra memory but eliminates redundant reads
- **Single vs Multiple FD**: The mandatory version uses one static variable, limiting it to one file descriptor at a time (addressed in bonus)

#### Edge Cases Handled

- Buffer size smaller than line length
- Buffer size larger than file size
- Files without trailing newline
- Empty files
- Single character files
- Very large buffer sizes (10000000+)
- Read errors (returns `NULL`)
- Invalid file descriptors (returns `NULL`)

## Resources

### Documentation and References

- [GNU C Library:  Low-Level I/O](https://www.gnu.org/software/libc/manual/html_node/Low_002dLevel-I_002dO.html)
- [C Programming:  Static Variables](https://www.geeksforgeeks.org/static-variables-in-c/)
- [File Descriptor Management in Unix](https://en.wikipedia.org/wiki/File_descriptor)
- [Memory Management in C](https://www.tutorialspoint.com/cprogramming/c_memory_management.htm)

### AI Usage

**AI tools were NOT used** in the development of this project in accordance with the 42 AI instructions for foundational projects.  This project was completed through: 

- Personal reasoning and problem-solving
- Peer learning and discussions with fellow students
- Reference to official C documentation
- Manual testing and debugging

The README creation utilized AI assistance for formatting and organization purposes only, after the project implementation was fully completed.

## Features

### Mandatory Part
- ✅ Reads one line at a time from a file descriptor
- ✅ Returns line with newline character (when present)
- ✅ Returns `NULL` on EOF or error
- ✅ Works with any `BUFFER_SIZE` (compile-time definition)
- ✅ Handles files and standard input
- ✅ No global variables
- ✅ Proper memory management (no leaks)
- ✅ Uses only one static variable (the `t_line` structure)

### Technical Highlights
- Custom memory management with `on_alloc_fail()` error handling
- Efficient string concatenation with `concat()` helper
- Substring extraction for line splitting
- Newline character detection with `index_of()`
- State preservation between function calls

## Author

**akaniber** - 42 Kocaeli

---

*"Because reading a line from a file descriptor is way too tedious."*