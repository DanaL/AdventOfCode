#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

typedef struct {
    int height;
    int width;
    char *sqs;
} Maze;

#define BUFF_LEN 1024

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

int main(void)
{
    FILE *fp = fopen("data/day10.txt", "r");
    char buffer[BUFF_LEN];

    Maze maze;
    bool in_maze = false;
    int rows = 0, width;    
    while (fgets(buffer, BUFF_LEN, fp)) {        
        int len = strlen(buffer);
        buffer[len - 1] = '\0';
        --len;
        if (len == 0)
            continue;
        
            ++rows;

        if (outer_wall(buffer) && !in_maze) {
            in_maze = true;

            width = strlen(buffer);
            maze.width = width;
            maze.sqs = malloc(width);
            
            memcpy(maze.sqs, buffer, width);
        }
        else if (outer_wall(buffer)) {
            // process maze
            maze.height = rows;
            maze.sqs = realloc(maze.sqs, rows * width);
            memcpy(maze.sqs + rows * width - width, buffer, width);
            print_maze(maze);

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
    
    return 0;
}