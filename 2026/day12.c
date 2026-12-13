#include <stdio.h>
#include <string.h>
#include <stdbool.h>

#define BUFF_LEN 1024
#define NUM_PLANS 36
#define PLAN_WIDTH 19

#define READ_RECURSIVE 1
#define READ_MUNDANE 2

enum { UP, DOWN, LEFT, RIGHT, NUM_DIRS };
static const int DR[4] = { -1, 1, 0, 0 };
static const int DC[4] = { 0, 0, -1, 1 };

typedef struct {
    int type;
    int steps;
} PathToExit;

typedef struct {
    int steps[4][4];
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

static bool in_bounds(int row, int col)
{
        return row >= 0 && row < PLAN_WIDTH && col >= 0 && col < PLAN_WIDTH;
}

void bfs(Plan *plan, int start)
{
    int area = PLAN_WIDTH * PLAN_WIDTH;
    int sqs[area];
    for (int j = 0; j < area; j++)
        sqs[j] = -1;
    sqs[start] = 0;

    int q[PLAN_WIDTH * PLAN_WIDTH];
    int head = 0, tail = 1;
    q[0] = start;

    while (head < tail) {
        int n = q[head++];
        int r = n / PLAN_WIDTH;
        int c = n % PLAN_WIDTH;

        for (int d = 0; d < NUM_DIRS; d++) {
            int adj_r = r + DR[d], adj_c = c + DC[d];
            if (!in_bounds(adj_r, adj_c))
                continue;
            int next = adj_r * PLAN_WIDTH + adj_c;
            if (plan->mundane[next] == '#')
                continue;
            if (sqs[next] == -1) {
                sqs[next] = sqs[n] + 1;
                q[tail++] = next;
            }            
        }
    }

    printf("top %d\n", sqs[start]);
    printf("left %d\n", sqs[171]);
    printf("right %d\n", sqs[189]);
    printf("bottom %d\n", sqs[351]);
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

    bfs(&plans[35], 9);

    return 0;
}