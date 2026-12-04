#include "plan.h"
#include "libft.h"
#include "ft_printf.h"
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

static unsigned int shift_add(uintmax_t *rem, uintmax_t pairs, uintmax_t add)
{
    if (*rem >= pairs - add) {
        *rem -= pairs - add;
        return 1;
    }
    *rem += add;
    return 0;
}

/* Compute round(inversions * 10000 / pairs) in 14 overflow-free binary steps. */
static unsigned int rounded_percentage(struct disorder d)
{
    if (d.pairs == 0)
        return 0;
    unsigned int pct = 0;
    uintmax_t rem = 0;
    for (int bit = 13; bit >= 0; bit--) {
        pct = pct * 2 + shift_add(&rem, d.pairs, rem);
        if ((10000u >> bit) & 1u)
            pct += shift_add(&rem, d.pairs, d.inversions);
    }
    if (rem >= (d.pairs / 2) + (d.pairs % 2))
        pct++;
    return pct;
}

static bool write_program(const struct program *program)
{
    static const char *const text[OP_COUNT] = {
        [OP_SA] = "sa\n", [OP_SB] = "sb\n", [OP_SS] = "ss\n",
        [OP_PA] = "pa\n", [OP_PB] = "pb\n",
        [OP_RA] = "ra\n", [OP_RB] = "rb\n", [OP_RR] = "rr\n",
        [OP_RRA] = "rra\n", [OP_RRB] = "rrb\n", [OP_RRR] = "rrr\n"
    };
    _Static_assert(sizeof(text) / sizeof(text[0]) == OP_COUNT,
        "text table must match operation enum");
    char buf[BUFSIZ];
    size_t buffered = 0;

    for (size_t i = 0; i < program->count; i++) {
        const char *op = text[program->ops[i]];
        size_t len = 0;
        while (op[len] != '\0')
            len++;
        if (buffered + len > sizeof(buf)) {
            if (ft_putnstr_fd(buf, STDOUT_FILENO, buffered) < 0)
                return false;
            buffered = 0;
        }
        for (size_t j = 0; j < len; j++)
            buf[buffered++] = op[j];
    }
    return buffered == 0 || ft_putnstr_fd(buf, STDOUT_FILENO, buffered) >= 0;
}

static bool write_benchmark(const struct input *input, const struct program *program)
{
    static const char *const names[] = {
        [REQ_ADAPTIVE] = "Adaptive",
        [REQ_SIMPLE] = "Simple",
        [REQ_MEDIUM] = "Medium",
        [REQ_COMPLEX] = "Complex"
    };
    static const char *const classes[] = {
        [METHOD_SIMPLE] = "O(n²)",
        [METHOD_MEDIUM] = "O(n√n)",
        [METHOD_COMPLEX] = "O(n log n)"
    };
    _Static_assert(sizeof(names) / sizeof(names[0]) == REQ_COMPLEX + 1,
        "names table must match strategy_request enum");
    _Static_assert(sizeof(classes) / sizeof(classes[0]) == METHOD_COMPLEX + 1,
        "classes table must match sort_method enum");
    const unsigned int pct = rounded_percentage(input->disorder);
    const char fraction[] = {
        (char)('0' + (pct % 100) / 10),
        (char)('0' + (pct % 10)),
        '\0'
    };
    unsigned int count[OP_COUNT] = {0};
    for (size_t i = 0; i < program->count; i++)
        count[program->ops[i]]++;

    return ft_dprintf(STDERR_FILENO,
                      "[bench] disorder: %u.%s%%\n"
                      "[bench] strategy: %s / %s\n"
                      "[bench] total_ops: %u\n"
                      "[bench] sa: %u  sb: %u  ss: %u  pa: %u  pb: %u\n"
                      "[bench] ra: %u  rb: %u  rr: %u  rra: %u  rrb: %u  rrr: %u\n",
                      pct / 100, fraction,
                      names[input->requested], classes[program->method],
                      (unsigned int)program->count,
                      count[OP_SA], count[OP_SB], count[OP_SS], count[OP_PA], count[OP_PB],
                      count[OP_RA], count[OP_RB], count[OP_RR], count[OP_RRA], count[OP_RRB], count[OP_RRR]) >= 0;
}

int main(int argc, char **argv)
{
    int status = 1;
    struct input input = read_input(argc, argv);
    struct program program = {0};

    if (input.status == INPUT_ERROR)
        goto done;
    if (input.status == INPUT_EMPTY) {
        status = 0;
        goto done;
    }

    program = build_program(&input);
    if (!program.ok || !write_program(&program))
        goto done;
    if (input.bench && !write_benchmark(&input, &program))
        goto done;
    status = 0;

done:
    free(input.ranks);
    free(program.ops);
    if (status != 0)
        (void)ft_putnstr_fd("Error\n", STDERR_FILENO, 6);
    return status;
}
