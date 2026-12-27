*This project has been created as part of the 42 curriculum by ael-mota.*

# get_next_line

## Description

**get_next_line** is a C programming project from the 42 curriculum whose goal is to implement a function that reads and returns a single line at a time from a file descriptor.

```c
char *get_next_line(int fd);
```

When called repeatedly in a loop, the function retrieves the content of a file or standard input (`stdin`) line by line—including the terminating newline character (`\n`) when present—until it reaches End-Of-File (EOF) or encounters an error, at which point it returns `NULL`.

### Project Scope
- **Mandatory part:** Reads from a single file descriptor using a `static` buffer to preserve unread bytes between consecutive calls, supporting any positive `BUFFER_SIZE` defined at compilation time.
- **Bonus part:** Extends the function to manage multiple file descriptors simultaneously (`static char *stash[1024]`) without losing the reading state of any individual descriptor.

---

## Instructions

### Compilation

Compile your test `main.c` together with the source files using `-D BUFFER_SIZE=<n>` to specify the read chunk size:

**Mandatory:**
```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line.c get_next_line_utils.c main.c -o gnl
./gnl
```

**Bonus (Multiple File Descriptors):**
```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line_bonus.c get_next_line_utils_bonus.c main.c -o gnl_bonus
./gnl_bonus
```

*(If `-D BUFFER_SIZE` is omitted during compilation, it defaults to `42` as defined in the header file).*

### Usage Example

```c
#include <fcntl.h>
#include <stdio.h>
#include "get_next_line.h"

int	main(void)
{
	int		fd;
	char	*line;

	fd = open("test.txt", O_RDONLY);
	if (fd < 0)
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

---

## Algorithm Explanation & Justification

Because `read()` operates on fixed byte chunks (`BUFFER_SIZE`) rather than line boundaries, a single `read()` call may retrieve only part of a line, an exact line, or multiple lines at once. To handle all cases deterministically with minimal overhead, the algorithm uses a **persistent static stash** split into three distinct phases:

1. **Buffered Accumulation (`read_and_stash`)**:
   - First checks if the existing `stash` already contains a `\n`; if so, it skips `read()` entirely to avoid unnecessary system calls and allocations.
   - Otherwise, it allocates a temporary buffer of size `BUFFER_SIZE + 1` and reads chunks in a loop, appending each chunk to `stash` via `ft_strjoin`.
   - **Optimization:** Searching for `\n` is performed on the newly read `buff` (`O(BUFFER_SIZE)`) rather than rescanning the entire growing `stash` on every iteration, keeping time complexity linear (`O(N)`) even on very long lines with small buffer sizes.
2. **Line Extraction (`extract_line`)**:
   - Measures the length up to and including the first `\n` (or `\0` at EOF), allocates an exact-sized string, and copies the line to return to the caller.
3. **Stash Cleanup (`clean_stash`)**:
   - Discards the extracted prefix from `stash`, retains any leftover characters after `\n` in a newly allocated string for the next `get_next_line()` call, and frees the old `stash` (or frees and resets it to `NULL` if no leftover data remains).

**Justification:**
- **Memory Efficiency:** Only unread leftover bytes are kept in static memory between calls, and every heap allocation is freed immediately upon consumption or error (`read` failure or `malloc` returning `NULL`).
- **Multi-FD Scalability (Bonus):** Indexing an array of static pointers by file descriptor (`static char *stash[1024]`) provides `O(1)` state lookup per descriptor with zero extra node overhead compared to linked-list approaches.

---

## Resources

### References
- **Linux Manual Pages:** `man 2 read`, `man 3 malloc`, `man 3 free`, `man 2 open`
- **C Storage Duration & Static Variables:** [cppreference — Storage-class specifiers](https://en.cppreference.com/w/c/language/storage_duration)
- **File Descriptors & POSIX I/O:** *The Linux Programming Interface* by Michael Kerrisk (Chapters 4 & 5: File I/O)

### Use of AI
AI assistance was used during the development of this project for the following specific tasks:
- **Debugging & Edge-Case Analysis:** Identifying memory leak paths and `NULL`-dereference edge cases under simulated `malloc()` failures (`NULL_CHECK`) and `read() == -1` error states.
- **Performance Optimization:** Analyzing time complexity in `read_and_stash` when handling large single-line files with small `BUFFER_SIZE` values.
