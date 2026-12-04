#ifndef INPUT_H
#define INPUT_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

enum strategy_request {
    REQ_ADAPTIVE,
    REQ_SIMPLE,
    REQ_MEDIUM,
    REQ_COMPLEX
};

enum input_status {
    INPUT_OK,
    INPUT_EMPTY,
    INPUT_ERROR
};

struct disorder {
    uintmax_t inversions;
    uintmax_t pairs;
};

struct input {
    enum input_status status;
    int *ranks;
    size_t count;
    enum strategy_request requested;
    bool bench;
    struct disorder disorder;
};

/* Return normalized ranks in [0, count) on INPUT_OK; disorder is populated
 * when requested == REQ_ADAPTIVE or bench == true (otherwise {0, 0}).
 * Other statuses own no memory. */
struct input read_input(int argc, char **argv);

#endif
