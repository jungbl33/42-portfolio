#include "get_next_line_bonus.h"
#include <limits.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>
#include <unistd.h>

struct fd_cache {
    struct fd_cache *next;
    int fd;
    size_t cursor;
    size_t buffered;
    char bytes[];
};

char *get_next_line(int fd)
{
    static struct fd_cache *pending;

    if (fd < 0 || BUFFER_SIZE <= 0)
        return NULL;
    const uintmax_t alloc_size = (uintmax_t)BUFFER_SIZE;
    if (alloc_size > SIZE_MAX - sizeof(struct fd_cache))
        return NULL;

    struct fd_cache **slot = &pending;
    while (*slot && (*slot)->fd != fd)
        slot = &(*slot)->next;
    struct fd_cache *cache = *slot;
    if (cache) {
        *slot = cache->next;
    } else {
        cache = malloc(sizeof(*cache) + (size_t)alloc_size);
        if (!cache)
            return NULL;
        cache->fd = fd;
        cache->cursor = 0;
        cache->buffered = 0;
    }

    const size_t read_cap = (size_t)alloc_size > INT_MAX ? INT_MAX : (size_t)alloc_size;
    char *line = NULL;
    size_t length = 0;
    size_t capacity = 0;

    for (;;) {
        if (cache->cursor == cache->buffered) {
            const ssize_t received = read(fd, cache->bytes, read_cap);
            if (received == 0) {
                free(cache);
                return line;
            }
            if (received < 0)
                break;
            cache->cursor = 0;
            cache->buffered = (size_t)received;
        }

        size_t end = cache->cursor;
        while (end < cache->buffered && cache->bytes[end] != '\n')
            end++;
        const bool complete = end < cache->buffered;
        if (complete)
            end++;
        const size_t span = end - cache->cursor;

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
            line[length + i] = cache->bytes[cache->cursor + i];
        length += span;
        line[length] = '\0';
        cache->cursor = end;
        if (complete) {
            if (cache->cursor < cache->buffered) {
                cache->next = pending;
                pending = cache;
            } else {
                free(cache);
            }
            return line;
        }
    }

    free(cache);
    free(line);
    return NULL;
}
