#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include <stdint.h>
#include <limits.h>
#include <inttypes.h>

#define BUFF_LEN 1024

#define TEST

#ifdef TEST
    #define NUM_PLANS 4
    #define PLAN_WIDTH 5
    #define INPUT_FILE "data/day12_test.txt"
#else
    #define NUM_PLANS 36
    #define PLAN_WIDTH 19
    #define INPUT_FILE "data/day12.txt"
#endif

#define READ_RECURSIVE 1
#define READ_MUNDANE 2

enum { UP, DOWN, LEFT, RIGHT, NUM_DIRS };
static const int DR[4] = { -1, 1, 0, 0 };
static const int DC[4] = { 0, 0, -1, 1 };

#define MID (PLAN_WIDTH / 2)
#define END (PLAN_WIDTH - 1)

#define BIG (INT64_MAX / 2)

static const int OPEN_ROW[4] = { 0, END, MID, MID };
static const int OPEN_COL[4] = { MID, MID, 0, END };

typedef struct {
    int64_t steps[4][4];
    char recursive[PLAN_WIDTH * PLAN_WIDTH];
    char mundane[PLAN_WIDTH * PLAN_WIDTH];
    uint8_t cat;
    char title;
} Plan;

void print_plan(Plan plan)
{
    printf("Plan %c\n\n", plan.title);
    char *s = plan.mundane;    
    char buffer[PLAN_WIDTH + 1] = {0};
    for (int j = 0; j < PLAN_WIDTH; j++) {
        memcpy(buffer, s, PLAN_WIDTH);
        printf("%s\n", buffer);
        s += PLAN_WIDTH;
    }
}

enum room_cat { DEAD_END = 0, 
                V_PIPE      = 0b00000001, 
                H_PIPE      = 0b00000010, 
                ELBOW_UR    = 0b00000100, 
                ELBOW_UL    = 0b00001000, 
                ELBOW_DR    = 0b00010000, 
                ELBOW_DL    = 0b00100000,  
                TEE_RIGHT   = V_PIPE | ELBOW_UR | ELBOW_DR, 
                TEE_LEFT    = V_PIPE | ELBOW_UL | ELBOW_DL, 
                TEE_UP      = H_PIPE | ELBOW_UL | ELBOW_UR, 
                TEE_DOWN    = H_PIPE | ELBOW_DL | ELBOW_DR, 
                FOUR_WAY    = TEE_UP | TEE_DOWN | V_PIPE };

// Bit for the passage between two openings. Symmetric: PAIR_BIT[a][b] ==
// PAIR_BIT[b][a]. The diagonal is 0 (an opening to itself isn't a passage).
static const int PAIR_BIT[NUM_DIRS][NUM_DIRS] = {
    [UP]    = { [DOWN] = V_PIPE,   [LEFT] = ELBOW_UL, [RIGHT] = ELBOW_UR },
    [DOWN]  = { [UP]   = V_PIPE,   [LEFT] = ELBOW_DL, [RIGHT] = ELBOW_DR },
    [LEFT]  = { [UP]   = ELBOW_UL, [DOWN] = ELBOW_DL, [RIGHT] = H_PIPE   },
    [RIGHT] = { [UP]   = ELBOW_UR, [DOWN] = ELBOW_DR, [LEFT]  = H_PIPE   },
};

static const char *TILE[64] = {
    [DEAD_END] = "#",
    [V_PIPE] = "│", [H_PIPE] = "─",
    [ELBOW_UR] = "└", [ELBOW_UL] = "┘",
    [ELBOW_DR] = "┌", [ELBOW_DL] = "┐",
    [TEE_RIGHT] = "├", [TEE_LEFT] = "┤",
    [TEE_DOWN] = "┬", [TEE_UP] =  "┴",
    [FOUR_WAY] = "┼"
};

uint8_t cat_for_plan(Plan plans[], int num_plans, char plan)
{
    for (int j = 0; j < num_plans; j++) {
        if (plans[j].title == plan)
            return plans[j].cat;
    }

    return 255;
}

void print_recursive(Plan plans[], int num_plans, Plan plan)
{
    printf("Plan %c\n\n", plan.title);
    for (int r = 0; r < PLAN_WIDTH; r++) {
        for (int c = 0; c < PLAN_WIDTH; c++) {
            int n = r * PLAN_WIDTH + c;
            uint8_t cat = cat_for_plan(plans, num_plans, plan.recursive[n]);
            printf("%s", TILE[cat]);
        }
        putchar('\n');
    }    
}

static bool in_bounds(int row, int col)
{
    return row >= 0 && row < PLAN_WIDTH && col >= 0 && col < PLAN_WIDTH;
}

void bfs(Plan *plan, int start_edge)
{
    int start_n = OPEN_ROW[start_edge] * PLAN_WIDTH + OPEN_COL[start_edge];
    int sqs[PLAN_WIDTH * PLAN_WIDTH];
    for (int j = 0; j < PLAN_WIDTH * PLAN_WIDTH; j++)
        sqs[j] = -1;
    sqs[start_n] = 0;

    int q[PLAN_WIDTH * PLAN_WIDTH];
    int head = 0, tail = 1;
    q[0] = start_n;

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

    for (int other_edge = 0; other_edge < 4; other_edge++) {
        if (other_edge == start_edge)
            continue;
        int other_n = OPEN_ROW[other_edge] * PLAN_WIDTH + OPEN_COL[other_edge];
        int steps = sqs[other_n];
        plan->steps[start_edge][other_edge] = steps;
        plan->steps[other_edge][start_edge] = steps;
    }    
}

void categorize_plan(Plan *plan) 
{
    for (int d = 0; d < NUM_DIRS; d++) {
        bfs(plan, d);
    }

    plan->cat = DEAD_END;
    for (int a = 0; a < NUM_DIRS; a++) {
        for (int b = a + 1; b < NUM_DIRS; b++) {
            if (plan->steps[a][b] != -1)
                plan->cat |= PAIR_BIT[a][b];
        }
    }
}

void foo(unsigned char title, const char *map, const int64_t steps_table[256][4][4], int64_t out[4][4])
{
    // build the initial matrix of connections
    int64_t matrix[PLAN_WIDTH * PLAN_WIDTH];
    for (int r = 0; r < PLAN_WIDTH; r++) {
        for (int c = 0; c < PLAN_WIDTH; c++) {
            unsigned char cell = map[r * PLAN_WIDTH + c];
            for (int d = 0; d < NUM_DIRS; d++) {
                int64_t adj_r = r + DR[d], adj_c = c + DR[d];                
                if (!in_bounds(adj_r, adj_c))
                    continue;
                unsigned char t = map[adj_r * PLAN_WIDTH + adj_c];
                int steps[4][4];
                memcpy(steps, steps_table[t], sizeof steps);
            }
        }
    }

    // int row = OPEN_ROW[UP];
    // int col = OPEN_COL[UP];
    
    // int64_t table[PLAN_WIDTH * PLAN_WIDTH];
    // for (int j = 0; j < PLAN_WIDTH * PLAN_WIDTH; j++)
    //     table[j] = INT_MAX;
    // table[row * PLAN_WIDTH + col] = 1; // 1 because it took one step to go from other room to this one??
    
    // for (int j = 0; j < PLAN_WIDTH * PLAN_WIDTH; j++) {
    //     putchar(map[j]);
    //     if ((j + 1) % PLAN_WIDTH == 0)
    //         putchar('\n');
    // }

    // out[3][2] = 77;
}

int main(void)
{
    unsigned char titles[NUM_PLANS] = {0};
    Plan plans[256] = {0};
    int np = 0, mode = 0;
    char buffer[BUFF_LEN];
    FILE *fp = fopen(INPUT_FILE, "r");
    char *s;
    unsigned char title;
    while (fgets(buffer, BUFF_LEN, fp)) {
        if (strstr(buffer, "Room")) {
            title = buffer[6];
            plans[title].title = title;
            mode = 0;
            s = NULL;
            titles[np++] = title;
        }
        else if (buffer[0] == '\n' && mode == 0) {
            mode = READ_RECURSIVE;
            s = plans[title].recursive;
        }
        else if (buffer[0] == '\n' && mode == READ_RECURSIVE) {
            mode = READ_MUNDANE;
            s = plans[title].mundane;
        }
        else if (strlen(buffer) > 1) {
            memcpy(s, buffer, PLAN_WIDTH);
            s += PLAN_WIDTH;
        }
    }

    int64_t steps[256][4][4] = {0};
    for (int j = 0; j < np; j++) {
        unsigned char title = titles[j];
        categorize_plan(&plans[title]);
        memcpy(steps[title], plans[title].steps, sizeof steps[title]);
    }
    
    int64_t next[4][4];
    foo('T', plans['T'].recursive, steps, next);

    return 0;
}