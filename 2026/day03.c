#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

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

void p1(Grid g)
{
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
}

bool is_sq(Grid g, int row_a, int col_a, int row_b, int col_b)
{
    int rise = row_b - row_a;
    int run = col_b - col_a;
    
    // third point
    int row_c = row_b + run;
    int col_c = col_b - rise;
    
    if (row_c < 0 || row_c >= g.h || col_c < 0 || col_c >= g.w)
        return false;
    if (g.s[g.w * row_c + col_c] != '#')
        return false;

    // fourth point
    int row_d = row_c - rise;
    int col_d = col_c - run;
    
    if (row_d < 0 || row_d >= g.h || col_d < 0 || col_d >= g.w)
        return false;
    if (g.s[g.w * row_d + col_d] != '#')
        return false;
    
    return true;
}

int check_from(Grid g, int row, int col)
{
    int sqs = 0;
    for (int other_r = row; other_r < g.h; other_r++) {
        for (int other_c = col + 1; other_c < g.w; other_c++) {
            int idx = g.w * other_r + other_c;
            if (g.s[idx] == '#' && is_sq(g, row, col, other_r, other_c)) {
                ++sqs;
             }
        }   
    }
    
    return sqs;
}

void p2(Grid g)
{
    int sqs = 0;
    for (int r = 0; r < g.h - 1; r++) {
        for (int c = 0; c < g.w - 1; c++) {
            if (g.s[r * g.w + c] == '#')
                sqs += check_from(g, r, c);
        }   
    }
    
    printf("P2: %d\n", sqs);
}

int main(void)
{
    Grid g = fetch_input();
    
    p1(g);
    p2(g);
    
    free(g.s);

    return 0;
}