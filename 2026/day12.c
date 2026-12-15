#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <stdint.h>
#include <inttypes.h>

#define DANA_HEAP_IMPLEMENTATION
#include "dana_heap.h"

#define BUFF_LEN 1024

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

int opposite(int dir)
{
    switch (dir) {
        case UP: return DOWN;
        case DOWN: return UP;
        case LEFT: return RIGHT;
        case RIGHT: return LEFT;
        default: return dir;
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

// For the dijkstra search
#define NUM_NODES (PLAN_WIDTH * PLAN_WIDTH * NUM_DIRS)
#define NODE(r, c, d) (((r) * PLAN_WIDTH + (c)) * NUM_DIRS + (d))

typedef struct {
    int row;
    int col;
    int dir;
    int64_t steps;
} Node;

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

int64_t node_priority(const void *item)
{
    const Node *n = item;

    return n->steps;
}

static void push_node(DHeap *q, int row, int col, int dir, int64_t steps)
{
    Node *n = malloc(sizeof *n);
    *n = (Node){ .row = row, .col = col, .dir = dir, .steps = steps };
    d_heap_push(q, n, node_priority);
}

void dijkstra(Node start, const char *map, const int64_t steps_table[256][4][4], int64_t out[4][4])
{
    // build the initial matrix of distances
    int64_t dist[NUM_NODES];
    bool done[NUM_NODES] = {0};
    for (int j = 0; j < NUM_NODES; j++)
        dist[j] = BIG;
    int start_n = NODE(start.row, start.col, start.dir);
    dist[start_n] = 0;
    DHeap *q = d_heap_new();
    push_node(q, start.row, start.col, start.dir, 0);

    Node *curr;
    while ((curr = d_heap_pop(q, node_priority))) {
        int n = NODE(curr->row, curr->col, curr->dir);

        // A doorway can be pushed more than once if a shorter route to it
        // turns up later. The first pop is the shortest; skip the rest.
        if (done[n]) {
            free(curr);
            continue;
        }
        done[n] = true;

        unsigned char t = map[curr->row * PLAN_WIDTH + curr->col];

        // Crossing edges: through this room to its other doorways
        for (int adj_dir = 0; adj_dir < NUM_DIRS; adj_dir++) {
            if (adj_dir == curr->dir)
                continue;

            int64_t cross = steps_table[t][curr->dir][adj_dir];
            if (cross == -1)
                continue;   // no route through this room between these doorways

            int adj_n = NODE(curr->row, curr->col, adj_dir);
            int64_t s = curr->steps + cross;
            if (s < dist[adj_n]) {
                dist[adj_n] = s;
                push_node(q, curr->row, curr->col, adj_dir, s);
            }
        }

        // Stepping edge: out through the doorway we're standing in, into the
        // facing doorway of the neighbouring room
        int adj_row = curr->row + DR[curr->dir];
        int adj_col = curr->col + DC[curr->dir];
        if (in_bounds(adj_row, adj_col)) {
            int adj_dir = opposite(curr->dir);
            int adj_n = NODE(adj_row, adj_col, adj_dir);
            int64_t s = curr->steps + 1;
            if (s < dist[adj_n]) {
                dist[adj_n] = s;
                push_node(q, adj_row, adj_col, adj_dir, s);
            }
        }

        free(curr);
    }

    d_heap_free(q);

    // Distances from the start doorway to each of the big room's doorways
    for (int d = 0; d < NUM_DIRS; d++) {
        int64_t s = dist[NODE(OPEN_ROW[d], OPEN_COL[d], d)];
        out[start.dir][d] = (s >= BIG) ? -1 : s;
    }    
}

void derecurse(int64_t steps_table[256][4][4], const unsigned char *titles, const Plan *plans)
{
    int64_t next_table[256][4][4] = {0};
    
    for (int t = 0; t < NUM_PLANS; t++) {
        unsigned char title = titles[t];

        // Search from each of the big room's outward-facing doorways; each
        // search fills row d of this room's next-level table
        for (int d = 0; d < NUM_DIRS; d++) {
            Node start = { .row = OPEN_ROW[d], .col = OPEN_COL[d], .dir = d, .steps = 0 };
            dijkstra(start, plans[title].recursive, steps_table, next_table[title]);
        }
    }

    memcpy(steps_table, next_table, sizeof next_table);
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
        title = titles[j];
        categorize_plan(&plans[title]);
        memcpy(steps[title], plans[title].steps, sizeof steps[title]);
    }
    
    for (int level = 1; level <= 9; level++) {
        derecurse(steps, titles, plans);       
    }
    
     printf("P1: %" PRId64 "\n", steps['T'][LEFT][RIGHT]);
    
    return 0;
}