#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <inttypes.h>

#define INSTR_COUNT 200
#define BUFF_LEN 1024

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

    Range *curr = malloc(BUFF_LEN * sizeof(Range));
    Range *next = malloc(BUFF_LEN * sizeof(Range));
    size_t curr_n = 1, cap = BUFF_LEN;

    curr[0].low = 2026;
    curr[0].high = 2026;
    
    for (int j = n - 1; j >= 0; j--) {
        Instr instr = program[j];
        size_t next_idx = 0;

        for (int k = 0; k < curr_n; k++) {
            Range range = curr[k];

            switch (instr.op) {
            case ADD:
                if (instr.cmp == '\0') {
                    next[next_idx].low = range.low - instr.x;
                    next[next_idx].high = range.high - instr.x;
                }                    
                else if (instr.cmp == '>' && range.high == instr.y)
                    next[next_idx].high -= instr.x;
                else if (instr.cmp == '<' && range.low == instr.y)
                    next[next_idx].low -= instr.x;
                break;
            case SUB:
                if (instr.cmp == '\0') {
                    next[next_idx].low = instr.x - range.low;
                    next[next_idx].high = instr.x - range.high;
                }
                else if (instr.cmp == '>' && range.high == instr.y)
                {
                    next[next_idx].low = instr.x - range.low;
                    next[next_idx].high = instr.x - range.high;
                }                    
                else if (instr.cmp == '<' && range.low == instr.y)
                {
                    next[next_idx].low = instr.x - range.low;
                    next[next_idx].high = instr.x - range.high;
                }
                break;
            }
            ++next_idx;
        }

        // copy next into range. Will need to sort next and check if we need to 
        // increase capacity eventually...
        for (int k = 0; k < next_idx; k++) {
            if (next[k].low > next[k].high) {
                int64_t tmp = next[k].low;
                next[k].low = next[k].high;
                next[k].high = tmp;
            }
            curr[k] = next[k];
        }
    }
  
    free(next);
    free(curr);

    return 0;
}