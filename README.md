*This project has been created as part of the 42 curriculum by ekablan*

# Get Next Line (GNL)

## Description
The **Get Next Line** project is a C programming exercise that aims to create a function capable of reading a file line by line. The goal is to implement the function:

`char *get_next_line(int fd);`

This function receives a file descriptor and returns the next line from the file, including the newline character (if present). If there is nothing left to read or if an error occurs, the function returns NULL.

This project focuses on:
- Using static variables to maintain leftover data between function calls,
- Handling edge cases in file reading (empty files, files without newline and so on)
- Efficient file reading with buffers
- Understand dynamic memory allocation and proper memory management in C programming. 

### Algorithm & Implementation

The get_next_line function reads the file incrementally using a BUFFER_SIZE buffer, instead of reading the entire file at once. This allows efficient memory usage.

Algorithm Steps:

1. Allocate a temporary buffer of size BUFFER_SIZE to read data from the file.
2. Read from the file until a newline (\n) or EOF is encountered.
3. Store leftover data after the newline in a static variable called remainder. This ensures that the function can continue reading from the correct position in subsequent calls.
4. Add the newly read buffer at the end of the previous remainder and extract the next line to return.
5. Update the remainder with any remaining characters after the newline.
6. Free any allocated memory when necessary to prevent memory leaks.

Key Functions:

gnl_strjoin – Joins two strings while handling memory efficiently. (reimplemented to make sure that strjoin handles memory leaks in case of remainder is not freed in read_and_store() properly.)

gnl_substr – Extracts a substring from a string.

extract_line – Returns the first line from the remainder.

update_remainder – Updates the static remainder for the next function call after extracting a line by removing the read line.

free_all – Safely frees memory in case of errors.

## Instructions
### Compilation
To compile the project, use: 

gcc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line.c get_next_line_utils.c -o gnl

(Adjust BUFFER_SIZE as needed for testing)

## Resources

[Geeks for Geeks] (https://www.geeksforgeeks.org/c/static-variables-in-c/)
* Used for understanding the fundamental concepts of static variables.

[Stack Overflow] (https://stackoverflow.com/questions/572547/what-does-static-mean-in-c)
* Various and plenty of Stack Overflow pages were used and review to gain different kinds of information regarding lseek(), read() and static variables.

[Linux manual pages(man pages)]
* Used as a reference to understand low-level behavior of functions such as read(), open(), close() lseek() and its parameters (SEEK_SET, SEEK_CUR, SEEK_END).

[YouTube]
* Used for understanding the fundamental concepts used in get_next_line. (Reviewed various amount of channels and tutorials)

## AI Usage

AI was used for structuring documentation and improving explanation clarity. All implementation, debugging, and testing were performed manually.