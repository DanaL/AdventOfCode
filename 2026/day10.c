#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <stdint.h>
#include <inttypes.h>
#include <limits.h>

#define DANA_HEAP_IMPLEMENTATION
#include "dana_heap.h"

typedef struct {
    uint16_t *keys;
    bool *used;
    size_t count;
    size_t capacity;
    int num_bots;
} VisitedSet;

#define MAX_BOTS 12
typedef struct {
    uint16_t robots[MAX_BOTS];
    int moves;
    int priority;
} MazeState;

typedef struct {
    int height;
    int width;
    char *sqs;
} Maze;

#define BUFF_LEN 1024

#define INVALID -1
#define UP 0
#define DOWN 1
#define LEFT 2
#define RIGHT 3
static int dirs[4] = { UP, DOWN, LEFT, RIGHT };

bool outer_wall(char *s) {
    if (*s != '#')
        return false;

    while (*s) {
        if (*s != '#')
            return false;
        ++s;
    }

    return true;
}

void print_maze(Maze maze)
{
    for (int j = 0; j < maze.height * maze.width; j++) {
        putchar(maze.sqs[j]);
        if ((j+1) % maze.width == 0)
            putchar('\n');
    }
}

int move(Maze maze, int n, int dir)
{
    int row = n / maze.width;
    int col = n % maze.width;

    switch (dir) {
        case UP: return (row - 1) * maze.width + col;
        case DOWN: return (row + 1) * maze.width + col;
        case LEFT: return row * maze.width + col - 1;
        case RIGHT: return row * maze.width + col + 1;
    }

    return -1;
}

uint64_t pathfind(Maze maze, int start) 
{
    uint64_t path_len = 0;
    int area = maze.height * maze.width;
    int *visited = malloc(area * sizeof *visited);
    for (int j = 0; j < area; j++)
        visited[j] = INT_MAX;
    visited[start] = 0;

    int *q = malloc(area * sizeof *q);
    q[0] = start;
    int head = 0, tail = 1;

    while (head < tail) {
        int n = q[head++];
        int steps = visited[n];

        if (maze.sqs[n] == 'S') {
            path_len = steps;
            break;
        }

        for (int d = 0; d < 4; d++) {
            int next = move(maze, n, dirs[d]);
            if (next != -1 && visited[next] == INT_MAX && maze.sqs[next] != '#') {
                q[tail++] = next;
                visited[next] = steps + 1;
            }
        }
    }

    free(q);
    free(visited);

    return path_len;
}

uint64_t walk_maze_p1(Maze maze)
{    
    uint64_t total_steps = 0;
    for (int j = maze.width; j < maze.height * maze.width; j++) {
        if (maze.sqs[j] == '@') {
            total_steps += pathfind(maze, j);
        }
    }

    return total_steps;
}

// FNV-1a hash
uint64_t hash_robot_pos(const uint16_t *robots, int num_bots)
{
    uint64_t h = 14695981039346656037ULL;
    for (int j = 0; j < num_bots; j++) {
        uint32_t v = (uint32_t) robots[j];
        for (int b = 0; b < 4; b++) {
            h ^= v & 0xFF;
            h *= 1099511628211ULL;
            v >>= 8;
        }
    }

    return h;
}

void visited_grow(VisitedSet *vs)
{
    size_t old_cap = vs->capacity;
    uint16_t *old_keys = vs->keys;
    bool *old_used = vs->used;

    vs->capacity *= 2;
    vs->used = calloc(vs->capacity, sizeof(bool));
    vs->keys = malloc(vs->capacity * vs->num_bots * sizeof(uint16_t));

    size_t mask = vs->capacity - 1;
    for (size_t j = 0; j < old_cap; j++) {
        if (!old_used[j])
            continue;

        uint16_t *key = &old_keys[j * vs->num_bots];
        size_t i = hash_robot_pos(key, vs->num_bots) & mask;
        while (vs->used[i])
            i = (i + 1) & mask;
        vs->used[i] = true;
        memcpy(&vs->keys[i * vs->num_bots], key, vs->num_bots * sizeof(uint16_t));
    }

    free(old_keys);
    free(old_used);
}

bool visited_add(VisitedSet *vs, const uint16_t *robots)
{
    size_t mask = vs->capacity - 1;
    size_t i = hash_robot_pos(robots, vs->num_bots) & mask;

    while (vs->used[i]) {
        if (memcmp(&vs->keys[i * vs->num_bots], robots, vs->num_bots * sizeof(uint16_t)) == 0)
            return false;
        i = (i + 1) & mask;
    }

    // should be grow the visited state?
    if ((vs->count + 1) * 10 > vs->capacity * 7) {
        visited_grow(vs);
        mask = vs->capacity - 1;
        i = hash_robot_pos(robots, vs->num_bots) & mask;
        while (vs->used[i])
            i = (i + 1) & mask;
    }

    vs->used[i] = true;
    memcpy(&vs->keys[i * vs->num_bots], robots, vs->num_bots * sizeof(uint16_t));
    ++vs->count;

    return true;
}

bool finished_p2(Maze *maze, const MazeState *state, int num_bots)
{
    for (int j = 0; j < num_bots; j++) {
        if (maze->sqs[state->robots[j]] != 'S')
            return false;
    }

    return true;
}

void print_board_state(Maze maze, MazeState state, int num_bots)
{    
    for (int j = 0; j < maze.height * maze.width; j++) {
        char ch = maze.sqs[j] != '@' ? maze.sqs[j] : '.';
        for (int k = 0; k < num_bots; k++) {
            if (state.robots[k] == j)
             ch = '@';
        }

        putchar(ch);
        if ((j+1) % maze.width == 0)
            putchar('\n');
    }
}

void floodfill(Maze maze, int *map, int start)
{
    int area = maze.height * maze.width;
    int *q = malloc(area * sizeof *q);
    q[0] = start;
    map[start] = 0;
    int head = 0, tail = 1;

    while (head < tail) {
        int n = q[head++];
        
        for (int d = 0; d < 4; d++) {
            int next = move(maze, n, dirs[d]);
            if (maze.sqs[next] != '#' && map[next] == INT_MAX) {
                q[tail++] = next;
                map[next] = map[n] + 1;
            }
        }
    }

    free(q);
}

int* calc_dist_map(Maze maze)
{
    int area = maze.height * maze.width;
    int *map = malloc(area * sizeof(int));
    for (int j = 0; j < area; j++) {
        map[j] = INT_MAX;
    }

    for (int j = 0; j < area; j++) {
        if (maze.sqs[j] == 'S') {
            floodfill(maze, map, j);
        }
    }

    return map;
}

int64_t state_priority(const void *item) 
{
    const MazeState *s = item;

    return s->priority;
}

uint64_t pathfind_p2(Maze maze, MazeState state, int num_bots) 
{
    uint64_t path_len = 0;
    int *dist_map = calc_dist_map(maze);

    VisitedSet vs = { .num_bots = num_bots, .capacity = 1 << 22, .count = 0 };
    vs.used = calloc(vs.capacity, sizeof(bool));
    vs.keys = malloc(vs.capacity * vs.num_bots * sizeof(uint16_t));
    
    DHeap *heap = d_heap_new();
    MazeState *start = malloc(sizeof *start);
    *start = state;
    d_heap_push(heap, start, state_priority);

    MazeState *curr;
    while ((curr = d_heap_pop(heap, state_priority))) {
        if (!visited_add(&vs, curr->robots)) {
            free(curr);
            continue;
        }

        if (finished_p2(&maze, curr, num_bots)) {
            path_len = curr->moves;
            free(curr);
            break;
        }
        
        for (int dir = 0; dir < 4; dir++) {            
            MazeState next = { .moves = curr->moves + 1 };
            for (int j = 0; j < num_bots; j++) {
                int mv = move(maze, curr->robots[j], dirs[dir]);
                
                if (maze.sqs[mv] == '#')
                    next.robots[j] = curr->robots[j];
                else
                    next.robots[j] = mv;
            }

            int h = 0;
            for (int j = 0; j < num_bots; j++) {
                if (dist_map[next.robots[j]] > h)
                    h = dist_map[next.robots[j]];
            }
            next.priority = next.moves + h;

            MazeState *n = malloc(sizeof *n);
            *n = next;
            d_heap_push(heap, n, state_priority);
        }

        free(curr);
    }

    while ((curr = d_heap_pop(heap, state_priority)))
        free(curr);
    d_heap_free(heap);
    free(vs.used);
    free(vs.keys);
    free(dist_map);

    return path_len;
}

uint64_t walk_maze_p2(Maze maze)
{
    int robots[12];
    int num_bots = 0;

    for (int j = maze.width; j < maze.height * maze.width; j++) {
        if (maze.sqs[j] == '@') {
            robots[num_bots++] = j;
        }
    }

    MazeState state = { .moves = 0 };
    for (int j = 0; j < num_bots; j++) {
        state.robots[j] = robots[j];
    }

    return pathfind_p2(maze, state, num_bots);;
}

int main(void)
{
    FILE *fp = fopen("data/day10.txt", "r");
    char buffer[BUFF_LEN];

    Maze maze;
    bool in_maze = false;
    int rows = 0, width;
    uint64_t total_steps_p1 = 1;
    uint64_t total_steps_p2 = 1;
    while (fgets(buffer, BUFF_LEN, fp)) {        
        int len = (int) strlen(buffer);
        buffer[len - 1] = '\0';
        --len;
        if (len == 0)
            continue;
        
        ++rows;

        if (outer_wall(buffer) && !in_maze) {
            in_maze = true;

            width = (int) strlen(buffer);
            maze.width = width;
            maze.sqs = malloc(width);
            
            memcpy(maze.sqs, buffer, width);
        }
        else if (outer_wall(buffer)) {
            maze.height = rows;
            maze.sqs = realloc(maze.sqs, rows * width);
            memcpy(maze.sqs + rows * width - width, buffer, width);
            
            total_steps_p1 *= walk_maze_p1(maze);
            total_steps_p2 *= walk_maze_p2(maze);

            in_maze = false;
            rows = 0;
            free(maze.sqs);
        }
        else {
            maze.sqs = realloc(maze.sqs, rows * width);
            memcpy(maze.sqs + rows * width - width, buffer, width);            
        }
    }
    fclose(fp);
    
    printf("P1: %" PRIu64 "\n", total_steps_p1);
    printf("P2: %" PRIu64 "\n", total_steps_p2);

    return 0;
}