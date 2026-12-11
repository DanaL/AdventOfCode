#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <inttypes.h>

#define BUFF_LEN 1024

int main(void)
{    
    int64_t acc = 2026;

    FILE *fp = fopen("data/day11.txt", "r");
    char buffer[BUFF_LEN];
    char *end, *cond;
    int64_t x, y;
    char op;
    while (fgets(buffer, BUFF_LEN, fp)) {
        if (strncmp(buffer, "acc = acc", 9) == 0) {
            x = strtoll(buffer + 11, &end, 10);            
            cond = strstr(end, "if");
            if (cond) {
                op = cond[7];
                y = strtoll(cond + 8, &end, 10);                
            } 
            else {
                op = '\0';
            }
            
            if (op == '\0')
                acc += x;
            else if (op == '>' && acc > y)
                acc += x;
            else if (op == '<' && acc < y)
                acc += x;
        }
        else {
            x = strtoll(buffer + 5, &end, 10);
            cond = strstr(end, "if");
            if (cond) {
                op = cond[7];
                y = strtoll(cond + 8, &end, 10);
            }
            else {
                op = '\0';
            }
                
            if (op == '\0')
                acc = x - acc;
            else if (op == '>' && acc > y)
                acc = x - acc;
            else if (op == '<' && acc < y)
                acc = x - acc;
        }
    }
    fclose(fp);

    printf("P1: %" PRId64 "\n", acc);

    return 0;
}