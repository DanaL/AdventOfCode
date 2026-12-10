#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <stdint.h>
#include <inttypes.h>
#include <limits.h>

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

uint64_t process_maze(Maze maze)
{
    //print_maze(maze);
    
    int count = 0;
    uint64_t total_steps = 0;
    for (int j = maze.width; j < maze.height * maze.width; j++) {
        if (maze.sqs[j] == '@') {
            total_steps += pathfind(maze, j);
            ++count;
        }
    }

    return total_steps;
}

int main(void)
{
    FILE *fp = fopen("data/day10.txt", "r");
    char buffer[BUFF_LEN];

    Maze maze;
    bool in_maze = false;
    int rows = 0, width;
    uint64_t total_steps = 1;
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
            
            total_steps *= process_maze(maze);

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
    
    printf("P1: %" PRIu64 "\n", total_steps);

    return 0;
}