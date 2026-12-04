#include "get_next_line.h"
#include <limits.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>
#include <unistd.h>

char *get_next_line(int fd)
{
    static char cache[BUFFER_SIZE > 0 ? BUFFER_SIZE : 1];
    static size_t cursor;
    static size_t buffered;

    if (fd < 0 || BUFFER_SIZE <= 0)
        return NULL;

    const size_t read_cap = (size_t)BUFFER_SIZE > INT_MAX ? INT_MAX : (size_t)BUFFER_SIZE;
    char *line = NULL;
    size_t length = 0;
    size_t capacity = 0;

    for (;;) {
        if (cursor == buffered) {
            const ssize_t received = read(fd, cache, read_cap);
            if (received == 0)
                return line;
            if (received < 0)
                break;
            cursor = 0;
            buffered = (size_t)received;
        }

        size_t end = cursor;
        while (end < buffered && cache[end] != '\n')
            end++;
        const bool complete = end < buffered;
        if (complete)
            end++;
        const size_t span = end - cursor;

        if (span >= SIZE_MAX - length)
            break;
        const size_t needed = length + span + 1;
        if (needed > capacity) {
            size_t next_cap = needed;
            if (!complete && capacity <= SIZE_MAX / 2 && capacity * 2 > needed)
                next_cap = capacity * 2;
            char *grown = malloc(next_cap);
            if (!grown)
                break;
            for (size_t i = 0; i < length; i++)
                grown[i] = line[i];
            free(line);
            line = grown;
            capacity = next_cap;
        }
        for (size_t i = 0; i < span; i++)
            line[length + i] = cache[cursor + i];
        length += span;
        line[length] = '\0';
        cursor = end;
        if (complete)
            return line;
    }

    cursor = buffered;
    free(line);
    return NULL;
}
