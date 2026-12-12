#include <stdio.h>
#include <string.h>

#define BUFF_LEN 1024
#define NUM_PLANS 36
#define PLAN_WIDTH 19

#define READ_RECURSIVE 1
#define READ_MUNDANE 2

typedef struct {
    char recursive[PLAN_WIDTH * PLAN_WIDTH];
    char mundane[PLAN_WIDTH * PLAN_WIDTH];
    char title;
} Plan;

void print_plan(Plan plan)
{
    printf("Plan %c\n\n", plan.title);
    char buffer[20] = {0};
    char *s = plan.recursive;    
    for (int j = 0; j < PLAN_WIDTH; j++) {
        memcpy(buffer, s, PLAN_WIDTH);
        printf("%s\n", buffer);
        s += 19;
    }
    putchar('\n');
    s = plan.mundane;    
    for (int j = 0; j < PLAN_WIDTH; j++) {
        memcpy(buffer, s, PLAN_WIDTH);
        printf("%s\n", buffer);
        s += 19;
    }
}

int main(void)
{
    Plan plans[NUM_PLANS] = {0};
    int np = -1, mode = 0;
    char buffer[BUFF_LEN];
    FILE *fp = fopen("data/day12.txt", "r");
    char *s;
    while (fgets(buffer, BUFF_LEN, fp)) {
        if (strstr(buffer, "Room")) {
            ++np;
            plans[np].title = buffer[6];
            mode = 0;
            s = NULL;
        }
        else if (buffer[0] == '\n' && mode == 0) {
            mode = READ_RECURSIVE;
            s = plans[np].recursive;
        }
        else if (buffer[0] == '\n' && mode == READ_RECURSIVE) {
            mode = READ_MUNDANE;
            s = plans[np].mundane;
        }
        else if (strlen(buffer) > 1) {
            memcpy(s, buffer, PLAN_WIDTH);
            s += PLAN_WIDTH;
        }
    }
    ++np;

    print_plan(plans[0]);
    print_plan(plans[34]);
    print_plan(plans[35]);

    return 0;
}