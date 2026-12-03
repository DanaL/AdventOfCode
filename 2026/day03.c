#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUFF_LEN 1024

typedef struct {
    char *s;
    int h;
    int w;
} Grid;

Grid fetch_input(void)
{    
    char *s = NULL;
    char buffer[BUFF_LEN];
    FILE *fp = fopen("data/day03.txt", "r");
    
    int size = 0;
    int curr = 0;
    int line_count = 0;
    int width = 0;
	while (fgets(buffer, BUFF_LEN, fp) != NULL) {
	   buffer[strlen(buffer) - 1] = '\0';	   
	   size += strlen(buffer);
	   s = realloc(s, size);

       for (int j = 0; j < strlen(buffer); j++) {
        s[curr++] = buffer[j];
       }

       width = strlen(buffer);       
	   ++line_count;
	}
	
	Grid g = { .s = s, .h = line_count, .w = width };
	
	fclose(fp);
	
	return g;
}

int scan_row(Grid g, int row, int sq_length)
{
    int count = 0;
    int col = 0;
    
    while (col + sq_length <= g.w) {
        char top_left = g.s[row * g.w + col];
        char top_right = g.s[row * g.w + col + sq_length - 1];
        char bottom_left = g.s[(row + sq_length - 1) * g.w + col];
        char bottom_right = g.s[(row + sq_length - 1) * g.w + col + sq_length - 1];
        
        if (top_left == '#' && top_right == '#' && bottom_left == '#' && bottom_right == '#') {
            ++count;
        }
        
        ++col;   
    }
    
    return count;
}

int main(void)
{
    Grid g = fetch_input();
    
    int num_sqs = 0;
    int sq_length = g.w;
    while (sq_length > 1) {
        int row = 0;
        while (row + sq_length <= g.h) {
            num_sqs += scan_row(g, row, sq_length);
            ++row;        
        }
        
        --sq_length;
    }

    printf("P1: %d\n", num_sqs);
    
    free(g.s);

    return 0;
}