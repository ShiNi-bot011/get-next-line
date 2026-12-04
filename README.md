*This project has been created as part of the 42 curriculum by shi-lai.*

# get_next_line

## Description

`get_next_line` is a C function that reads and returns one line from a file descriptor each time it is called. A line may be read from a regular file or standard input, and it includes the trailing newline character when the newline is present in the input.

The project introduces static variables and stateful read operations. Because `read()` can read more data than is needed for one line, unread bytes must be saved between function calls. This project uses a static stash to retain those bytes until the next call.

The mandatory implementation includes:

- `get_next_line(int fd)`: reads and returns the next line.
- `read_fill()`: repeatedly reads from the file descriptor and adds data to the stash.
- `extract_line()`: separates the next line from the stash.
- `update_stash()`: removes the returned line and keeps the remaining bytes.
- `clear_stash()`: frees allocated memory during cleanup.

## Instructions

### Compilation

The source files must remain at the root of the repository. Compile the project with:

```sh
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line.c get_next_line_utils.c
```

When `BUFFER_SIZE` is not defined, the implementation uses `42` as a default value.

The buffer size can be changed during compilation to test small and large reads:

```sh
cc -Wall -Wextra -Werror -D BUFFER_SIZE=1 get_next_line.c get_next_line_utils.c
cc -Wall -Wextra -Werror -D BUFFER_SIZE=9999 get_next_line.c get_next_line_utils.c
```

### Usage example

```c
#include "get_next_line.h"
#include <fcntl.h>
#include <stdio.h>

int	main(void)
{
	int		fd;
	char	*line;

	fd = open("example.txt", O_RDONLY);
	if (fd < 0)
		return (1);
	line = get_next_line(fd);
	while (line)
	{
		printf("%s", line);
		free(line);
		line = get_next_line(fd);
	}
	close(fd);
	return (0);
}
```

To read from standard input, pass `STDIN_FILENO` as the file descriptor.

## Algorithm

### Development and debugging process

The implementation evolved through several debugging stages. The first version established the basic idea of reading data, finding a newline, extracting a line, and keeping the rest for the next call. This version was difficult to reason about because reading, allocation, pointer ownership, stash updates, and EOF cleanup were all closely connected.

The implementation was then separated into smaller functions:

- `read_fill` reads data and appends it to the stash.
- `extract_line` calculates and copies the next returned line.
- `update_stash` removes the returned line and preserves any remainder.
- `clear_stash` centralizes allocated-memory cleanup.

Several common risks were encountered while writing and debugging the code:

- Reinitializing the static stash on every function call instead of preserving it between calls.
- Reading a chunk containing multiple lines and losing or overwriting bytes after the first newline.
- Returning a line without enough space for the null terminator.
- Updating the stash before allocation succeeds and losing the original data.
- Freeing the same pointer twice or freeing a pointer that has already been cleared.
- Confusing `read()`'s return values: `> 0` means more data, `0` means EOF, and `-1` means an error.
- Treating an allocation failure or read error as an ordinary empty EOF state.
- Returning `""` after the real last line because an empty stash was not detected.
- Keeping the read buffer longer than necessary instead of freeing it after the line is extracted.

### 1. Buffer allocation

`get_next_line` rejects negative file descriptors and invalid buffer sizes. It then allocates a buffer with room for `BUFFER_SIZE` bytes plus the null terminator.

### 2. Reading and preserving data

A static pointer named `stash` retains data between calls. It is initially `NULL` and is updated as bytes are read.

`read_fill` reads up to `BUFFER_SIZE` bytes at a time and appends each successfully read buffer to the stash. Reading continues until the stash contains a newline or `read()` reaches EOF or reports an error.

The stash is useful because `read()` may return a chunk containing more than one line. It preserves the extra data rather than reading and processing the entire file in one call.

### 3. Extracting a line

`extract_line` determines how much of the stash belongs in the next returned line:

- If the stash contains `\n`, the line length includes all characters through that newline.
- Otherwise, the line includes every remaining character before the null terminator.

A new buffer is allocated for the returned line, allowing the caller to free it independently.

### 4. Updating the stash

`update_stash` removes the line that was just extracted:

- If a newline remains, the bytes after that newline become the new stash.
- If no newline remains, the old stash is freed because there is no unread data left.

This operation ensures that repeated calls can return consecutive lines without rereading the file.

### 5. EOF and error handling

`get_next_line` returns `NULL` when the stash is empty or unavailable. This includes an empty file, a completed read, and a read error.

The initial stash check in `get_next_line` prevents calls after EOF from extracting an empty value or an extra empty line. The buffer is freed after each call, and the line allocation is freed only after `get_next_line` returns it to the caller.

### Memory ownership

The function owns the static stash and temporary read buffer while they are in use. `clear_stash` frees the stash or buffer where appropriate. `get_next_line` returns a separately allocated line, so the caller is responsible for freeing each returned line.

## Resources

- C `read()` documentation: <https://man7.org/linux/man-pages/man2/read.2.html>
- C `malloc()` and `free()` documentation: <https://man7.org/linux/man-pages/man3/malloc.3.html>
- 42 Get Next Line subject PDF
- 42 C Coding Standard / Norm documentation
- Official 42 intranet AI FAQ

### AI usage

AI was used as a learning and review aid while developing this project. It helped explain C concepts such as static variables, `read()` behavior, pointer ownership, heap allocation, EOF detection, and memory cleanup. It was also used to outline an implementation structure, reason through edge cases, prepare test ideas, inspect diffs, spot potential errors, interpret test output and compiler diagnostics, and check formatting.

The implementation itself was progressively written, compiled, traced with GDB and a compiler, tested with multiple `BUFFER_SIZE` values, and corrected through debugging. The final source was checked against the 42 Norm before submission. AI assistance was also used to organize this README and polish its technical explanation.
