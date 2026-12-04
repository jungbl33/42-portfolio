#ifndef PLAN_H
#define PLAN_H

#include "input.h"

enum sort_method {
    METHOD_SIMPLE,
    METHOD_MEDIUM,
    METHOD_COMPLEX
};

enum operation {
    OP_SA,
    OP_SB,
    OP_SS,
    OP_PA,
    OP_PB,
    OP_RA,
    OP_RB,
    OP_RR,
    OP_RRA,
    OP_RRB,
    OP_RRR
};

enum {
    OP_COUNT = OP_RRR + 1
};

struct program {
    enum operation *ops;
    size_t count;
    enum sort_method method;
    bool ok;
};

/* Borrow valid input. Return owned operations on ok=true, or discard partial work. */
struct program build_program(const struct input *input);

#endif
