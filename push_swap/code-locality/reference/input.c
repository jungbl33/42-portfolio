#include "input.h"
#include "libft.h"
#include <limits.h>
#include <stdlib.h>

static int parse_options(int argc, char **argv, enum strategy_request *requested, bool *bench)
{
    bool selector_seen = false;
    int first = 1;

    while (first < argc) {
        if (!ft_strcmp(argv[first], "--bench")) {
            if (*bench)
                return -1;
            *bench = true;
            first++;
            continue;
        }
        enum strategy_request selected;
        if (!ft_strcmp(argv[first], "--adaptive"))
            selected = REQ_ADAPTIVE;
        else if (!ft_strcmp(argv[first], "--simple"))
            selected = REQ_SIMPLE;
        else if (!ft_strcmp(argv[first], "--medium"))
            selected = REQ_MEDIUM;
        else if (!ft_strcmp(argv[first], "--complex"))
            selected = REQ_COMPLEX;
        else
            break;
        if (selector_seen)
            return -1;
        selector_seen = true;
        *requested = selected;
        first++;
    }
    return first;
}

static bool parse_one_int(const char **cursor, int *out)
{
    const char *p = *cursor;
    const bool negative = (*p == '-');
    if (negative || *p == '+')
        p++;
    if (!ft_isdigit((unsigned char)*p))
        return false;

    const int limit = negative ? INT_MIN : -INT_MAX; /* Accumulate negative to validate INT_MIN safely */
    int acc = 0;
    while (*p != '\0' && !ft_isspace((unsigned char)*p)) {
        if (!ft_isdigit((unsigned char)*p))
            return false;
        const int digit = *p - '0';
        if (acc < limit / 10 || (acc == limit / 10 && digit > -(limit % 10)))
            return false;
        acc = acc * 10 - digit;
        p++;
    }
    *out = negative ? acc : -acc;
    *cursor = p;
    return true;
}

static bool parse_integers(int first, int argc, char **argv, int **out_values, size_t *out_count)
{
    int *values = NULL;
    size_t count = 0;
    size_t capacity = 0;

    for (int i = first; i < argc; i++) {
        const char *cursor = argv[i];
        while (ft_isspace((unsigned char)*cursor))
            cursor++;
        if (*cursor == '\0')
            goto fail;
        while (*cursor != '\0') {
            int val = 0;
            if (!parse_one_int(&cursor, &val) || count == (size_t)INT_MAX)
                goto fail;
            if (count == capacity) {
                size_t next_cap = capacity ? capacity * 2 : 32;
                if (next_cap > (size_t)INT_MAX)
                    next_cap = (size_t)INT_MAX;
                if (next_cap > SIZE_MAX / sizeof(*values))
                    goto fail;
                int *grown = malloc(next_cap * sizeof(*grown));
                if (!grown)
                    goto fail;
                if (count > 0)
                    ft_memcpy(grown, values, count * sizeof(*values));
                free(values);
                values = grown;
                capacity = next_cap;
            }
            values[count++] = val;
            while (ft_isspace((unsigned char)*cursor))
                cursor++;
        }
    }
    *out_values = values;
    *out_count = count;
    return true;

fail:
    free(values);
    return false;
}

/* Sort (value, index) pairs to assign compressed ranks and reject duplicates in O(n log n). */
static bool normalize_ranks(int *values, size_t n)
{
    if (n <= 1) {
        if (n == 1)
            values[0] = 0;
        return true;
    }
    struct pair {
        int value;
        size_t index;
    };
    if (n > SIZE_MAX / sizeof(struct pair) / 2)
        return false;
    struct pair *work = malloc(n * 2 * sizeof(*work));
    if (!work)
        return false;

    for (size_t i = 0; i < n; i++)
        work[i] = (struct pair){.value = values[i], .index = i};

    struct pair *src = work;
    struct pair *dst = work + n;
    for (size_t width = 1; width < n;) {
        for (size_t start = 0; start < n;) {
            const size_t mid = width > n - start ? n : start + width;
            const size_t end = width > n - mid ? n : mid + width;
            size_t left = start, right = mid, out = start;
            while (left < mid && right < end)
                dst[out++] = src[left].value <= src[right].value ? src[left++] : src[right++];
            while (left < mid)
                dst[out++] = src[left++];
            while (right < end)
                dst[out++] = src[right++];
            start = end;
        }
        struct pair *tmp = src;
        src = dst;
        dst = tmp;
        width = width > n / 2 ? n : width * 2;
    }

    for (size_t i = 1; i < n; i++) {
        if (src[i].value == src[i - 1].value) {
            free(work);
            return false;
        }
    }
    for (size_t i = 0; i < n; i++)
        values[src[i].index] = (int)i;
    free(work);
    return true;
}

static bool measure_disorder(const int *ranks, size_t n, struct disorder *out)
{
    if (n < 2) {
        *out = (struct disorder){0, 0};
        return true;
    }
    uintmax_t left = n;
    uintmax_t right = n - 1;
    if (left % 2 == 0)
        left /= 2;
    else
        right /= 2;
    if (left > UINTMAX_MAX / right || n == SIZE_MAX)
        return false;

    size_t *tree = ft_calloc(n + 1, sizeof(*tree));
    if (!tree)
        return false;

    uintmax_t inversions = 0;
    for (size_t i = 0; i < n; i++) {
        size_t slot = (size_t)ranks[i] + 1;
        size_t prefix = 0;
        for (size_t at = slot; at > 0; at -= at & -at)
            prefix += tree[at];
        inversions += i - prefix;
        for (; slot <= n; slot += slot & -slot)
            tree[slot]++;
    }
    free(tree);
    out->inversions = inversions;
    out->pairs = left * right;
    return true;
}

struct input read_input(int argc, char **argv)
{
    enum strategy_request requested = REQ_ADAPTIVE;
    bool bench = false;
    const int first = parse_options(argc, argv, &requested, &bench);
    if (first < 0)
        return (struct input){.status = INPUT_ERROR};

    int *values = NULL;
    size_t count = 0;
    if (!parse_integers(first, argc, argv, &values, &count))
        return (struct input){.status = INPUT_ERROR};
    if (count == 0) {
        free(values);
        return (struct input){.status = INPUT_EMPTY, .requested = requested, .bench = bench};
    }

    struct disorder disorder = {0, 0};
    if (!normalize_ranks(values, count)
        || ((requested == REQ_ADAPTIVE || bench)
            && !measure_disorder(values, count, &disorder))) {
        free(values);
        return (struct input){.status = INPUT_ERROR};
    }

    return (struct input){
        .status = INPUT_OK,
        .ranks = values,
        .count = count,
        .requested = requested,
        .bench = bench,
        .disorder = disorder,
    };
}
