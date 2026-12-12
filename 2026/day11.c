#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <inttypes.h>

#define INSTR_COUNT 200
#define BUFF_LEN 1024
#define RANGE_CAP 1000000

#define ADD 1
#define SUB 2
#define END 0

typedef struct {
    int64_t x;
    int64_t y;
    uint8_t line_num;
    uint8_t op;
    char cmp;
} Instr;

typedef struct {
    int64_t low;
    int64_t high;
} Range;

int64_t exec(const Instr *program, int64_t initial)
{
    int64_t acc = initial;

    int n = 0;
    Instr instr;
    do
    {
        instr = program[n++];
        switch (instr.op) {
            case ADD:
                if (instr.cmp == '\0')
                    acc += instr.x;
                else if (instr.cmp == '>' && acc > instr.y)
                    acc += instr.x;
                else if (instr.cmp == '<' && acc < instr.y)
                    acc += instr.x;
                break;
            case SUB:
                if (instr.cmp == '\0')
                    acc = instr.x - acc;
                else if (instr.cmp == '>' && acc > instr.y)
                    acc = instr.x - acc;
                else if (instr.cmp == '<' && acc < instr.y)
                    acc = instr.x - acc;
                break;
        }
    } 
    while (instr.op != END);

    return acc;
}

static inline int64_t max64(int64_t a, int64_t b)
{
    return a > b ? a : b;
}

static inline int64_t min64(int64_t a, int64_t b)
{
    return a < b ? a : b;
}

static void push_range(Range *ranges, size_t *count, int64_t low, int64_t high)
{
    if (low > high)
        return;

    ranges[*count].low = low;
    ranges[*count].high = high;
    ++*count;
}

static int cmp_ranges(const void *a, const void *b)
{
    Range range_a = *(const Range *)a;
    Range range_b = *(const Range *)b;

    if (range_a.low < range_b.low) return -1;
    if (range_a.low > range_b.low) return 1;
    return 0;
}

int main(void)
{
    Instr program[INSTR_COUNT] = {0};
    FILE *fp = fopen("data/day11.txt", "r");
    char buffer[BUFF_LEN];
    char *end, *cond;
    int n = 0;
    while (fgets(buffer, BUFF_LEN, fp)) {
        program[n].line_num = n + 1;
        if (strncmp(buffer, "acc = acc", 9) == 0) {
            program[n].op = ADD;
            program[n].x = strtoll(buffer + 11, &end, 10);

            cond = strstr(end, "if");
            if (cond) {
                program[n].cmp = cond[7];
                program[n].y = strtoll(cond + 8, &end, 10);                
            } 
            else {
                program[n].cmp = '\0';
            }
        }
        else {
            program[n].op = SUB;
            program[n].x = strtoll(buffer + 5, &end, 10);

            cond = strstr(end, "if");
            if (cond) {
                program[n].cmp = cond[7];
                program[n].y = strtoll(cond + 8, &end, 10);
            }
            else {
                program[n].cmp = '\0';
            }
        }

        ++n;
    }
    fclose(fp);
        
    int64_t p1 = exec(program, 2026);
    printf("P1: %" PRId64 "\n", p1);

    Range *curr = malloc(RANGE_CAP * sizeof(Range));
    Range *next = malloc(RANGE_CAP * sizeof(Range));
    size_t curr_len = 1, cap = RANGE_CAP;

    curr[0].low = 2026;
    curr[0].high = 2026;
    
    for (int j = n - 1; j >= 0; j--) {
        Instr instr = program[j];
        size_t next_idx = 0;

        // Each range in curr can produce at most 2 in next.
        if (2 * curr_len > cap) {
            fprintf(stderr, "Too many ranges at line %d: %zu (cap %zu)\n",
                    j + 1, curr_len, cap);
            exit(EXIT_FAILURE);
        }

        for (size_t k = 0; k < curr_len; k++) {
            Range range = curr[k];

            switch (instr.op) {
            case ADD:
                if (instr.cmp == '\0') {
                    push_range(next, &next_idx,
                               range.low - instr.x,
                               range.high - instr.x);
                }
                else if (instr.cmp == '>') {
                    // false branch
                    push_range(next, &next_idx,
                               range.low,
                               min64(range.high, instr.y));

                    // true branch
                    push_range(next, &next_idx,
                               max64(range.low - instr.x, instr.y + 1),
                               range.high - instr.x);
                }
                else if (instr.cmp == '<') {
                    // true branch
                    push_range(next, &next_idx,
                               range.low - instr.x,
                               min64(range.high - instr.x, instr.y - 1));

                    // false branch
                    push_range(next, &next_idx,
                               max64(range.low, instr.y),
                               range.high);
                }
                break;
            case SUB:                
                if (instr.cmp == '\0') {
                    push_range(next, &next_idx,
                            instr.x - range.high,
                            instr.x - range.low);
                }
                else if (instr.cmp == '>')
                {
                    // true branch
                    push_range(next, &next_idx, max64(
                        instr.x - range.high, instr.y + 1), instr.x - range.low);

                    // false branch
                    push_range(next, &next_idx,
                               range.low,
                               min64(range.high, instr.y));
                }
                else if (instr.cmp == '<')
                {
                    // true branch
                    push_range(next, &next_idx, instr.x - range.high, 
                        min64(instr.x - range.low, instr.y - 1));
                        
                    // false branch
                    push_range(next, &next_idx,
                               max64(range.low, instr.y),
                               range.high);
                }
                break;
            }
        }

        // I don't imagine this'll happen in the problem data?
        if (next_idx == 0) {
            curr_len = 0;
            continue;
        }

        qsort(next, next_idx, sizeof(Range), cmp_ranges);

        // Merge overlapping/adjacent ranges from next into curr. r is the
        // range being built; it's written out when a gap is found, and once
        // more at the end.
        size_t idx = 0;
        Range r = next[0];
        for (size_t m = 1; m < next_idx; m++) {
            if (r.high >= next[m].low - 1) {
                r.high = max64(r.high, next[m].high);
            }
            else {
                curr[idx++] = r;
                r = next[m];
            }
        }
        curr[idx++] = r;

        curr_len = idx;
    }
  
    int64_t sum = 0;
    for (size_t j = 0; j < curr_len; j++) {
        sum += curr[j].high - curr[j].low + 1;
    }
    printf("P1: %" PRId64 "\n", sum);

    free(next);
    free(curr);

    return 0;
}