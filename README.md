# get_next_line

A C implementation of `get_next_line`, a function that reads and returns one line at a time from a file descriptor.

## Files

- `get_next_line.h` — Header file with prototypes, includes, and default `BUFFER_SIZE` (`42`).
- `get_next_line.c` — Core line-reading logic (`get_next_line`, `get_joined_buffer`, `append_buffer`).
- `get_next_line_utils.c` — String and memory helper functions (`ft_strlen`, `ft_strchr`, `ft_strdup`, `ft_strjoin`, `ft_substr`).

## Prototype

```c
char	*get_next_line(int fd);
```

### Return Value
- Returns the next line read from `fd`, including the terminating `\n` (unless the end of the file is reached without a trailing newline).
- Returns `NULL` when there is nothing left to read (EOF) or if an error occurs (`fd < 0`, `BUFFER_SIZE < 1`, `read` failure, or allocation failure).
- The caller is responsible for freeing the returned string.

## How It Works

1. A `static char *buffer` preserves unread characters across consecutive calls to `get_next_line`.
2. `get_joined_buffer` checks if `buffer` is `NULL` or does not yet contain a `\n`. Only then does it call `read(fd, temp, BUFFER_SIZE)` in a loop, appending chunks via `append_buffer` until a newline or EOF is reached.
3. `get_next_line` extracts everything up to and including `\n` into `ret_line`, saves any remaining characters back into `buffer`, frees the old `buffer`, and returns `ret_line`.

## Compilation & Usage

Compile with your own `main.c` and optionally override `BUFFER_SIZE` at compile time:

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line.c get_next_line_utils.c main.c -o gnl
```

If `-D BUFFER_SIZE=...` is omitted, it defaults to `42`.

### Example `main.c`

```c
#include <fcntl.h>
#include <stdio.h>
#include "get_next_line.h"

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

## Notes

- Written in compliance with 42 Norminette rules (max 25 lines per function).
- Handles invalid file descriptors, `BUFFER_SIZE` values `< 1`, empty files, files without a trailing newline, and read/allocation errors without memory leaks.
