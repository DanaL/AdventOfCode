#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <stdint.h>
#include <inttypes.h>
#include <limits.h>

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
    
} MazeState;

void state_free(MazeState *state)
{
    free(state->robots);
    free(state);
}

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

bool in_bounds(Maze maze, int row, int col)
{
    return row >= 0 && row < maze.height && col >= 0 && col < maze.width;
}

int move(Maze maze, int n, int dir)
{
    int row = n / maze.width;
    int col = n % maze.width;

    switch (dir) {
        case UP: 
            if (in_bounds(maze, row - 1, col)) 
                return (row - 1) * maze.width + col;
            break;
        case DOWN: 
            if (in_bounds(maze, row + 1, col)) 
                return (row + 1) * maze.width + col;
            break;
        case LEFT:
            if (in_bounds(maze, row, col - 1)) 
                return row * maze.width + col - 1;
            break;
        case RIGHT:
            if (in_bounds(maze, row, col + 1)) 
                return row * maze.width + col + 1;
            break;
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
uint64_t hash_robot_pos(const int *robots, int num_bots)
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

void visited_grow(VisistedSet *vs)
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

bool visited_add(VisitedSet *vs, const int *robots)
{
    size_t mask = vs->capacity - 1;
    size_t i = hash_robot_pos(robots, vs->num_bots) & mask;

    while (vs->used[i]) {
        if (memcmp(&vs->keys[i * vs->num_bots], robots, vs->num_bots * sizeof(int)) == 0)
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
    memcpy(&vs->keys[i * vs->num_bots], robots, vs->num_bots * sizeof(int));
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

#define Q_CHUNK 2 << 15
uint64_t pathfind_p2(Maze maze, MazeState state, int num_bots) 
{
    VisitedSet vs = { .num_bots = num_bots, .capacity = 1 << 22, .count = 0 };
    vs.used = calloc(vs.capacity, sizeof(bool));
    vs.keys = malloc(vs.capacity * vs.num_bots * sizeof(uint16_t));

    MazeState *q = malloc(Q_CHUNK * sizeof(MazeState));
    q[0] = state;
    int head = 0, tail = 1;
    uint64_t path_len = 0;
    int area = maze.height * maze.width;
    
    while (head < tail) {
        MazeState curr = q[head++];

        if (finished_p2(&maze, &curr, num_bots)) {
            path_len = curr.moves;
            break;
        }
        
        for (int dir = 0; dir < 4; dir++) {
            MazeState next = { .moves = curr.moves + 1 };
            for (int j = 0; j < num_bots; j++) {
                int mv = move(maze, curr.robots[j], dir);
                next.robots[j] = maze.sqs[mv] != '#' ? mv : curr.robots[j];
            }


            int next = move(maze,)
            
            
            
            int next = move(maze, n, dirs[d]);
            if (next != -1 && visited[next] == INT_MAX && maze.sqs[next] != '#') {
                q[tail++] = next;
                visited[next] = steps + 1;
            }
        }
    }

    free(q);
    free(vs.used);
    free(vs.keys);

    return path_len;
}

uint64_t walk_maze_p2(Maze maze)
{
    uint64_t total_steps = 0;
    int robots[20];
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

    pathfind_p2(maze, state, num_bots);

    return total_steps;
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