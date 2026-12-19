#include "get_next_line_bonus.h"

int main()
{
    int     fd1;
    char    *line;

    fd1 = open("test.txt", O_RDONLY);
    if (fd1 < 0)
        return (1);
    close(fd1);
    line = get_next_line(fd1);
    while (line)
    {
        printf("%s", line);
        free(line);
        line = get_next_line(fd1);
    }
    close(fd1);
    return (0);
}