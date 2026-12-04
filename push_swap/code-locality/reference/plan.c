#include "plan.h"
#include "libft.h"
#include <limits.h>
#include <stdlib.h>

enum stack_id {
    STACK_A = 0,
    STACK_B = 1
};

struct stacks {
    int *cells;
    size_t capacity;
    size_t head[2];
    size_t size[2];
};

struct commands {
    enum operation *items;
    size_t count;
    size_t capacity;
};

struct run {
    enum operation op;
    size_t count;
};

struct insertion {
    struct run shared;
    struct run a;
    struct run b;
};

static int stack_at(const struct stacks *s, enum stack_id side, size_t depth)
{
    size_t pos = s->head[side] + depth;
    if (pos >= s->capacity)
        pos -= s->capacity;
    return s->cells[(size_t)side * s->capacity + pos];
}

static size_t stack_locate(const struct stacks *s, enum stack_id side, int rank)
{
    for (size_t depth = 0; depth < s->size[side]; depth++) {
        if (stack_at(s, side, depth) == rank)
            return depth;
    }
    return SIZE_MAX;
}

static void swap_side(struct stacks *s, enum stack_id side)
{
    if (s->size[side] < 2)
        return;
    int *items = s->cells + (size_t)side * s->capacity;
    const size_t first = s->head[side];
    const size_t second = first + 1 == s->capacity ? 0 : first + 1;
    const int tmp = items[first];
    items[first] = items[second];
    items[second] = tmp;
}

static void rotate_side(struct stacks *s, enum stack_id side)
{
    if (s->size[side] < 2)
        return;
    int *items = s->cells + (size_t)side * s->capacity;
    size_t tail = s->head[side] + s->size[side];
    if (tail >= s->capacity)
        tail -= s->capacity;
    items[tail] = items[s->head[side]];
    s->head[side] = s->head[side] + 1 == s->capacity ? 0 : s->head[side] + 1;
}

static void reverse_side(struct stacks *s, enum stack_id side)
{
    if (s->size[side] < 2)
        return;
    int *items = s->cells + (size_t)side * s->capacity;
    const int bottom = stack_at(s, side, s->size[side] - 1);
    s->head[side] = s->head[side] == 0 ? s->capacity - 1 : s->head[side] - 1;
    items[s->head[side]] = bottom;
}

static void push_side(struct stacks *s, enum stack_id from, enum stack_id to)
{
    if (s->size[from] == 0)
        return;
    const int top = stack_at(s, from, 0);
    s->head[from] = s->head[from] + 1 == s->capacity ? 0 : s->head[from] + 1;
    s->size[from]--;
    s->head[to] = s->head[to] == 0 ? s->capacity - 1 : s->head[to] - 1;
    s->cells[(size_t)to * s->capacity + s->head[to]] = top;
    s->size[to]++;
}

static void stacks_apply(struct stacks *s, enum operation op)
{
    switch (op) {
    case OP_SA:  swap_side(s, STACK_A); break;
    case OP_SB:  swap_side(s, STACK_B); break;
    case OP_SS:  swap_side(s, STACK_A); swap_side(s, STACK_B); break;
    case OP_PA:  push_side(s, STACK_B, STACK_A); break;
    case OP_PB:  push_side(s, STACK_A, STACK_B); break;
    case OP_RA:  rotate_side(s, STACK_A); break;
    case OP_RB:  rotate_side(s, STACK_B); break;
    case OP_RR:  rotate_side(s, STACK_A); rotate_side(s, STACK_B); break;
    case OP_RRA: reverse_side(s, STACK_A); break;
    case OP_RRB: reverse_side(s, STACK_B); break;
    case OP_RRR: reverse_side(s, STACK_A); reverse_side(s, STACK_B); break;
    }
}

/* Failure leaves both commands and stacks unchanged. */
static bool emit_op(struct stacks *s, struct commands *cmds, enum operation op)
{
    if (cmds->count == UINT_MAX)
        return false;
    if (cmds->count == cmds->capacity) {
        size_t cap = 64;
        if (cmds->capacity > UINT_MAX / 2)
            cap = UINT_MAX;
        else if (cmds->capacity > 0)
            cap = cmds->capacity * 2;
        if (cap > SIZE_MAX / sizeof(*cmds->items))
            return false;
        enum operation *items = malloc(cap * sizeof(*items));
        if (!items)
            return false;
        if (cmds->count > 0)
            ft_memcpy(items, cmds->items, cmds->count * sizeof(*items));
        free(cmds->items);
        cmds->items = items;
        cmds->capacity = cap;
    }
    cmds->items[cmds->count++] = op;
    stacks_apply(s, op);
    return true;
}

static bool rotate_to_rank(struct stacks *s, struct commands *cmds, enum stack_id side, int rank)
{
    size_t count = stack_locate(s, side, rank);
    if (count == SIZE_MAX)
        return false;
    enum operation op = (side == STACK_A) ? OP_RA : OP_RB;
    if (count > s->size[side] - count) {
        count = s->size[side] - count;
        op = (side == STACK_A) ? OP_RRA : OP_RRB;
    }
    for (size_t i = 0; i < count; i++) {
        if (!emit_op(s, cmds, op))
            return false;
    }
    return true;
}

enum {
    SMALL_MAX_N = 5,
    SMALL_MAX_DEPTH = 8,
    SMALL_STATE_SPACE = 18750 /* 6 * 5^5 unique base-5 encodings of (size_a, A..., B...) */
};

static size_t encode_small_state(const struct stacks *s)
{
    size_t key = s->size[STACK_A];
    for (size_t i = 0; i < s->size[STACK_A]; i++)
        key = key * SMALL_MAX_N + (size_t)stack_at(s, STACK_A, i);
    for (size_t i = 0; i < s->size[STACK_B]; i++)
        key = key * SMALL_MAX_N + (size_t)stack_at(s, STACK_B, i);
    return key;
}

static bool search_small(struct stacks *trial, unsigned char *seen,
                         enum operation *path, size_t depth, size_t limit,
                         size_t goal)
{
    static const enum operation inverse[OP_COUNT] = {
        [OP_SA] = OP_SA, [OP_SB] = OP_SB, [OP_SS] = OP_SS,
        [OP_PA] = OP_PB, [OP_PB] = OP_PA,
        [OP_RA] = OP_RRA, [OP_RB] = OP_RRB, [OP_RR] = OP_RRR,
        [OP_RRA] = OP_RA, [OP_RRB] = OP_RB, [OP_RRR] = OP_RR
    };
    const size_t key = encode_small_state(trial);
    if (key == goal)
        return true;
    const unsigned char remaining = (unsigned char)(limit - depth);
    if (depth == limit || seen[key] >= remaining)
        return false;
    seen[key] = remaining;

    for (enum operation op = OP_SA; op <= OP_RRR; op++) {
        stacks_apply(trial, op);
        if (encode_small_state(trial) != key) {
            path[depth] = op;
            if (search_small(trial, seen, path, depth + 1, limit, goal))
                return true;
            stacks_apply(trial, inverse[op]);
        }
    }
    return false;
}

static bool sort_small(struct stacks *stacks, struct commands *cmds)
{
    const size_t n = stacks->size[STACK_A];
    int cells[SMALL_MAX_N * 2];
    for (size_t i = 0; i < n; i++)
        cells[i] = stack_at(stacks, STACK_A, i);

    size_t goal = n;
    for (size_t i = 0; i < n; i++)
        goal = goal * SMALL_MAX_N + i;

    unsigned char seen[SMALL_STATE_SPACE];
    enum operation path[SMALL_MAX_DEPTH];
    size_t limit = 0;

    for (; limit <= SMALL_MAX_DEPTH; limit++) {
        ft_bzero(seen, sizeof(seen));
        struct stacks trial = {.cells = cells, .capacity = n, .size = {n, 0}};
        if (search_small(&trial, seen, path, 0, limit, goal))
            break;
    }
    if (limit > SMALL_MAX_DEPTH)
        return false;
    for (size_t i = 0; i < limit; i++) {
        if (!emit_op(stacks, cmds, path[i]))
            return false;
    }
    return true;
}

static bool sort_simple(struct stacks *stacks, struct commands *cmds)
{
    const size_t n = stacks->size[STACK_A];
    int low_rank = 0;
    int high_rank = (int)n - 1;

    while (stacks->size[STACK_A] > 0) {
        size_t low = stack_locate(stacks, STACK_A, low_rank);
        size_t high = stack_locate(stacks, STACK_A, high_rank);
        if (low > stacks->size[STACK_A] - low)
            low = stacks->size[STACK_A] - low;
        if (high > stacks->size[STACK_A] - high)
            high = stacks->size[STACK_A] - high;
        const bool take_high = high < low;
        if (!rotate_to_rank(stacks, cmds, STACK_A, take_high ? high_rank : low_rank)
            || !emit_op(stacks, cmds, OP_PB))
            return false;
        if (take_high) {
            if (stacks->size[STACK_B] > 1 && !emit_op(stacks, cmds, OP_RB))
                return false;
            high_rank--;
        } else {
            low_rank++;
        }
    }
    if (!rotate_to_rank(stacks, cmds, STACK_B, (int)n - 1))
        return false;
    while (stacks->size[STACK_B] > 0) {
        if (!emit_op(stacks, cmds, OP_PA))
            return false;
    }
    return true;
}

/* Requires size[STACK_A] > 0 with ranks in [0, n); guarantees keep[0] == 1. */
static char *find_backbone(const struct stacks *stacks)
{
    const size_t n = stacks->size[STACK_A];
    if (n > SIZE_MAX / sizeof(int) / 3)
        return NULL;
    char *keep = ft_calloc(n, sizeof(*keep));
    int *work = malloc(n * 3 * sizeof(*work));
    if (!keep || !work) {
        free(keep);
        free(work);
        return NULL;
    }

    int *ranks = work;
    int *tails = work + n;
    int *prev = work + n * 2;
    const size_t zero = stack_locate(stacks, STACK_A, 0);
    for (size_t i = 0; i < n; i++) {
        size_t idx = zero + i;
        if (idx >= n)
            idx -= n;
        ranks[i] = stack_at(stacks, STACK_A, idx);
    }

    size_t length = 0;
    for (size_t i = 0; i < n; i++) {
        const int rank = ranks[i];
        size_t lo = 0, hi = length;
        while (lo < hi) {
            const size_t mid = lo + (hi - lo) / 2;
            if (tails[mid] < rank)
                lo = mid + 1;
            else
                hi = mid;
        }
        prev[rank] = lo ? tails[lo - 1] : -1;
        tails[lo] = rank;
        if (lo == length)
            length++;
    }
    for (int rank = tails[length - 1]; rank >= 0; rank = prev[rank])
        keep[rank] = 1;
    free(work);
    return keep;
}

/* Stack A must contain rank 0 in sorted ring order; B must be non-empty. */
static struct insertion best_insertion(const struct stacks *stacks)
{
    struct insertion best = {0};
    size_t best_cost = SIZE_MAX;
    int best_rank = INT_MAX;
    const size_t size_a = stacks->size[STACK_A];
    const size_t size_b = stacks->size[STACK_B];
    const size_t zero = stack_locate(stacks, STACK_A, 0);

    for (size_t b = 0; b < size_b; b++) {
        const size_t br = b ? size_b - b : 0;
        if (b > best_cost && br > best_cost) /* Cannot beat or tie best_cost */
            continue;
        const int rank = stack_at(stacks, STACK_B, b);
        size_t lo = 0;
        size_t hi = size_a;
        while (lo < hi) {
            const size_t mid = lo + (hi - lo) / 2;
            size_t idx = zero + mid;
            if (idx >= size_a)
                idx -= size_a;
            if (stack_at(stacks, STACK_A, idx) < rank)
                lo = mid + 1;
            else
                hi = mid;
        }
        size_t a = zero;
        if (lo < size_a) {
            a = zero + lo;
            if (a >= size_a)
                a -= size_a;
        }
        const size_t ar = a ? size_a - a : 0;
        const size_t fwd = a < b ? a : b;
        const size_t rev = ar < br ? ar : br;
        const struct insertion choices[4] = {
            {.shared = {OP_RR, fwd}, .a = {OP_RA, a - fwd}, .b = {OP_RB, b - fwd}},
            {.shared = {OP_RRR, rev}, .a = {OP_RRA, ar - rev}, .b = {OP_RRB, br - rev}},
            {.a = {OP_RA, a}, .b = {OP_RRB, br}},
            {.a = {OP_RRA, ar}, .b = {OP_RB, b}}
        };
        for (size_t i = 0; i < 4; i++) {
            const size_t cost = choices[i].shared.count + choices[i].a.count + choices[i].b.count;
            if (cost < best_cost || (cost == best_cost && rank < best_rank)) {
                best = choices[i];
                best_cost = cost;
                best_rank = rank;
            }
        }
    }
    return best;
}

static bool sort_medium(struct stacks *stacks, struct commands *cmds)
{
    char *keep = find_backbone(stacks);
    if (!keep)
        return false;
    for (size_t left = stacks->size[STACK_A]; left > 0; left--) {
        const enum operation op = keep[stack_at(stacks, STACK_A, 0)] ? OP_RA : OP_PB;
        if (!emit_op(stacks, cmds, op)) {
            free(keep);
            return false;
        }
    }
    free(keep);

    while (stacks->size[STACK_B] > 0) {
        const struct insertion move = best_insertion(stacks);
        const struct run runs[] = {move.shared, move.a, move.b, {OP_PA, 1}};
        for (size_t i = 0; i < 4; i++) {
            for (size_t j = 0; j < runs[i].count; j++) {
                if (!emit_op(stacks, cmds, runs[i].op))
                    return false;
            }
        }
    }
    return rotate_to_rank(stacks, cmds, STACK_A, 0);
}

static bool radix_step(struct stacks *stacks, struct commands *cmds,
                       size_t *count, enum operation op)
{
    if (*count == UINT_MAX)
        return false;
    (*count)++;
    if (cmds)
        return emit_op(stacks, cmds, op);
    stacks_apply(stacks, op);
    return true;
}

/* Run with cmds == NULL to count ops without recording; codes == NULL uses identity. */
static bool radix_run(struct stacks *stacks, struct commands *cmds,
                      const int *codes, int base, size_t *out_count)
{
    const size_t n = stacks->size[STACK_A];
    size_t count = 0;
    enum stack_id src = STACK_A;

    for (int place = 1; place < (int)n;) {
        const enum operation push = (src == STACK_B) ? OP_PA : OP_PB;
        const enum operation rot_src = (src == STACK_B) ? OP_RB : OP_RA;
        const enum operation rot_dst = (src == STACK_B) ? OP_RA : OP_RB;
        for (int first = 0; first < base; first += 2) {
            for (size_t left = stacks->size[src]; left > 0; left--) {
                const int val = stack_at(stacks, src, 0);
                const int key = codes ? codes[val] : val;
                const int digit = (key / place) % base;
                if (digit == first || digit == first + 1) {
                    if (!radix_step(stacks, cmds, &count, push))
                        return false;
                    if (digit == first + 1 && !radix_step(stacks, cmds, &count, rot_dst))
                        return false;
                } else if (!radix_step(stacks, cmds, &count, rot_src)) {
                    return false;
                }
            }
        }
        src = (src == STACK_A) ? STACK_B : STACK_A;
        if (place > (int)n / base)
            break;
        place *= base;
    }
    if (src == STACK_B) {
        for (size_t left = stacks->size[STACK_B]; left > 0; left--) {
            if (!radix_step(stacks, cmds, &count, OP_PA))
                return false;
        }
    }
    *out_count = count;
    return true;
}

/* Trial radix_run on identity 0..n-1 produces permutation P = trial.A; setting
 * best_codes[r] = P[r] makes replay map rank r to slot r with identical ops. */
static bool sort_complex(struct stacks *stacks, struct commands *cmds)
{
    const size_t n = stacks->size[STACK_A];
    int *best_codes = malloc(n * sizeof(*best_codes));
    int *arena = malloc(n * 2 * sizeof(*arena));
    bool ok = false;
    if (!best_codes || !arena)
        goto done;

    size_t best_count = SIZE_MAX;
    int best_base = 2;
    for (int base = 2; base <= 11; base++) {
        for (size_t i = 0; i < n; i++)
            arena[i] = (int)i;
        struct stacks trial = {.cells = arena, .capacity = n, .size = {n, 0}};
        size_t count = 0;
        if (!radix_run(&trial, NULL, NULL, base, &count))
            goto done;
        if (count < best_count) {
            best_count = count;
            best_base = base;
            for (size_t i = 0; i < n; i++)
                best_codes[i] = stack_at(&trial, STACK_A, i);
        }
    }

    size_t unused = 0;
    ok = radix_run(stacks, cmds, best_codes, best_base, &unused);

done:
    free(best_codes);
    free(arena);
    return ok;
}

static enum sort_method select_method(const struct disorder *d, enum strategy_request req)
{
    switch (req) {
    case REQ_SIMPLE:
        return METHOD_SIMPLE;
    case REQ_MEDIUM:
        return METHOD_MEDIUM;
    case REQ_COMPLEX:
        return METHOD_COMPLEX;
    case REQ_ADAPTIVE:
        if (!d->pairs || d->inversions <= (d->pairs - 1) / 5) /* Disorder < 20% */
            return METHOD_SIMPLE;
        if (d->inversions <= (d->pairs - 1) / 2)              /* Disorder < 50% */
            return METHOD_MEDIUM;
        return METHOD_COMPLEX;
    }
    return METHOD_COMPLEX;
}

struct program build_program(const struct input *input)
{
    struct program program = {
        .method = select_method(&input->disorder, input->requested),
        .ok = false
    };
    const size_t n = input->count;
    if (n == 0) {
        program.ok = true;
        return program;
    }
    if (n > SIZE_MAX / sizeof(int) / 2)
        return program;

    int *arena = malloc(n * 2 * sizeof(*arena));
    if (!arena)
        return program;
    ft_memcpy(arena, input->ranks, n * sizeof(*arena));
    struct stacks stacks = {.cells = arena, .capacity = n, .size = {n, 0}};
    struct commands cmds = {0};

    bool sorted_ok = false;
    if (n <= SMALL_MAX_N) {
        sorted_ok = sort_small(&stacks, &cmds);
    } else {
        bool cyclic = true;
        for (size_t i = 0; i < n; i++) {
            const int cur = input->ranks[i];
            const int next = input->ranks[i + 1 == n ? 0 : i + 1];
            if (next != (cur + 1 == (int)n ? 0 : cur + 1)) {
                cyclic = false;
                break;
            }
        }
        if (cyclic) {
            sorted_ok = rotate_to_rank(&stacks, &cmds, STACK_A, 0);
        } else {
            switch (program.method) {
            case METHOD_SIMPLE:
                sorted_ok = sort_simple(&stacks, &cmds);
                break;
            case METHOD_MEDIUM:
                sorted_ok = sort_medium(&stacks, &cmds);
                break;
            case METHOD_COMPLEX:
                sorted_ok = sort_complex(&stacks, &cmds);
                break;
            }
        }
    }

    free(arena);
    if (!sorted_ok) {
        free(cmds.items);
        return program;
    }
    program.ops = cmds.items;
    program.count = cmds.count;
    program.ok = true;
    return program;
}
