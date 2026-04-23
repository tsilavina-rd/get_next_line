*This project has been created as part of the 42 curriculum by tsilaran.*

#   Description

`get_next_line()` is a fundemental projet on curriculum at 42.

**Goals :**

The goal of this project is to write a function in C capable to read one files line by line, reagardless the size of files or length of line itself.

**Prototype :**

```c
    char    *get_next_line(int fd);
```

**How the function work :**

-   It return one full line per call, including the newline character (`\n`) if it exists.
-   It return NULL when there is nothing left to read or if an error occurs.

**Skills developed :**

-   ***Dynamic Memory Management :*** Using malloc and free effeciently.
-   ***Memory Leak Prevention :*** Ensuring every allocated byte is accounted for.
-   ***The read Function :*** Understanding how to pull data from a file stream.
-   ***Static Variables :*** Preserving data between successive function calls.
-   ***Understande `define` :*** with `BUFFER_SIZE` can be change with `-D BUFFER_SIZE=n`

#   Instruction

**Instalation :**

```bash
    git clone git@vogsphere.42antananarivo.mg:vogsphere/intra-uuid-ad7f5342-31fe-4ec7-9bcc-c29fd20bcaf4-7231662-tsilaran gnl

```

**You can use it as your main :**

```c
    #include <stdio.h>  // library for printf
    #include <fcntl.h>  // library for open and close
    #include "get_next_line.h" // reference of get_next_line

    int main(void)
    {
        int     fd;
        char    *line;

        fd = open("file.txt", O_RDONLY); // OPEN the file descriptor
        
        line = get_next_line(fd); // call the function to take the first line
        printf("%s", line); // write the value that we get on files.
        free(line);

        close(fd);
        get_next_line(-1);
        return (0);
    }
```

**Compilation and Execution :**

```bash
    cc -Wall -Wextra -Werror main.c get_next_line.c get_next_line_utils.c && ./a.out
```

#   Resources 

Here you can see some links of the sites who help me to understand some concept.

-   [get_next_line - Guide](https://42-cursus.gitbook.io/guide/1-rank-01/get_next_line) : Here you can see more information for `get_next_line`.
-   [Documentation for read](https://man7.org/linux/man-pages/man2/read.2.html) : Here you can learn more about the function `read`.
-   [Documentation for static variable](https://www.geeksforgeeks.org/c/static-variables-in-c/) : Here you can read the documentation of `static variable`.
-   [Video for static variable](https://youtu.be/Hm5Jc7ajZsk): Here you can see how the `static variable` works.

For this project I used AI to understand the goal of this project and some concept like the good habits to complete an `array` of `char` is, copy **byte** by **byte** but not return an pointer of `char *`.

#   Additional section 

The most efficient way to handle get_next_line is by using a static variable combined with a loop that reads into a temporary buffer.

**Logic**

-   **Read:** Call `read()` using a specific `BUFFER_SIZE` and append the results into a static variable (the "stash").

-   **Check:** After each read, check if the stash contains a newline (\n). If not, repeat the `read` until a `newline` is found or `EOF` (End Of File) is reached.

-   **Extract:** Once a `\n` is present, extract the content from the start of the `stash` up to the first `\n`. This becomes the string to return.

-   **Save**: Update the static variable to hold only the "leftover" characters that come after the newline, preserving them for the next function call

**Justification**

-   **Persistent State:** Using a static variable is the only way to "remember" where the previous read left off without using global variables (which are forbidden).

-   **Flexibility:** This approach works regardless of whether `BUFFER_SIZE` is 1, 42, or 10,000,000. It handles "partial lines" (where a read doesn't find a `\n`) and "multiple lines" (where one read contains several `\n`) equally well.

-   **Memory Efficiency:** I have used an `array` of `char` to the data after the (`\n`) and to avoid the memory leaks.