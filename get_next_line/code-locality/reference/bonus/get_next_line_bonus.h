#ifndef GET_NEXT_LINE_BONUS_H
#define GET_NEXT_LINE_BONUS_H

#include <stdio.h>

#ifndef BUFFER_SIZE
#define BUFFER_SIZE BUFSIZ
#endif

/* Return the next line from fd including '\n' (caller frees), or NULL on EOF/error. */
char *get_next_line(int fd);

#endif
