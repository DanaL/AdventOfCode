#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>

#define BUFF_LEN 1024
#define NAME_LEN 7

typedef struct {
    char name[NAME_LEN];
    int x;
    int y;
} Relative;

typedef struct {
    int x;
    int y;
} Coords;

typedef struct {
    char a[NAME_LEN];
    char b[NAME_LEN];
} Between;

typedef struct {
    int col;
} Column;

#define REL 0
#define COORD 1
#define BETWEEN 2
#define COL 3

typedef struct {
    char name[NAME_LEN];
    int type;
    union {
        Relative rval;
        Coords cval;
        Between bval;
        Column colval;
    } u;
} Clue;

// A little, dumb hashtable
#define TABLE_SIZE 1024
#define BUCKET_LEN 8

typedef struct {
    int count;
    Clue items[BUCKET_LEN];
} Bucket;

static Bucket clues[TABLE_SIZE];

static unsigned hash(const char *s)
{
    unsigned h = 2166136261u;
    while (*s) {
        h ^= (unsigned char)*s++;
        h *= 16777619u;
    }

    return h & (TABLE_SIZE - 1);
}

void table_insert(const Clue *c)
{
    Bucket *b = &clues[hash(c->name)];
    if (b->count == BUCKET_LEN) {
        fprintf(stderr, "Bucket full for %s\n", c->name);
        exit(1);
    }

    b->items[b->count++] = *c;
}

Clue *table_find(const char *name) 
{
    Bucket *b = &clues[hash(name)];
    for (int j = 0; j < b->count; j++) {
        if (strcmp(b->items[j].name, name) == 0)
            return &b->items[j];
    }

    return NULL;
}

// Redundant to table_find, really, but makes conceptual sense to me
bool table_has_key(const char *name)
{
    Bucket *b = &clues[hash(name)];
    for (int j = 0; j < b->count; j++) {
        if (strcmp(b->items[j].name, name) == 0)
            return true;
    }

    return false;
}

int str_index_of(const char *s, char ch)
{
    char *pos = strchr(s, ch);
    if (pos == NULL)
        return -1;
    return pos - s;
}

Clue parse_line(char *s)
{
    char *sub, *end;
    int p = str_index_of(s, ' ');    
    Clue clue = {0};
    memcpy(clue.name, s, p);
    clue.name[p] = '\0';

    if ((sub = strstr(s, "between")) != NULL) {
        clue.type = BETWEEN;

        sub += 8;
        end = strchr(sub, ' ');
        memcpy(clue.u.bval.a, sub, end - sub);        
        clue.u.bval.a[end - sub] = '\0';
        end += 5; // skip " and "
        strcpy(clue.u.bval.b, end);
    }
    else if (strstr(s, "from")) {
        clue.type = REL;

        sub = strstr(s, "is") + 2;
        clue.u.rval.x = strtol(sub, &end, 10);
        ++end;
        clue.u.rval.y = strtol(end, &end, 10);
        sub = strstr(end, "from") + 5;
        strcpy(clue.u.rval.name, sub);        
    }
    else {
        clue.type = COORD;

        sub = strstr(s, "at") + 2;
        clue.u.cval.x = strtol(sub, &end, 10);
        ++end;
        clue.u.cval.y = strtol(end, NULL, 10);        
    }

    return clue;
}

Clue make_col(char *name, int col_num)
{
    Clue col = {0};
    strcpy(col.name, name);
    col.type = COL;
    col.u.colval.col = col_num;

    return col;
}

void print_clue(const Clue *clue)
{
    printf("%s ", clue->name);
    switch (clue->type) {
        case REL:
            printf("is ");
            if (clue->u.rval.x > 0)
                putchar('+');
            printf("%d,", clue->u.rval.x);
            if (clue->u.rval.y > 0)
                putchar('+');
            printf("%d from %s.\n", clue->u.rval.y, clue->u.rval.name);            
            break;
        case BETWEEN:
            printf("is between %s and %s.\n", clue->u.bval.a, clue->u.bval.b);
            break;
        case COORD:
            printf("is at %d,%d.\n", clue->u.cval.x, clue->u.cval.y);
            break;
    }
}

Coords calc_coords(const char *name)
{
    Clue *clue = table_find(name);
    if (!clue) {
        fprintf(stderr, "Unknown clue '%s'\n", name);
        exit(1);
    }
    
    if (clue->type == COORD)
        return clue->u.cval;

    Coords result;
    switch (clue->type) {
        case REL:
            Relative rel = clue->u.rval;
            Coords base = calc_coords(rel.name);
            result.x = base.x + rel.x;
            result.y = base.y + rel.y;
            break;
        case BETWEEN:
            Between between = clue->u.bval;            
            Coords a = calc_coords(between.a);
            Coords b = calc_coords(between.b);
            result.x = (a.x + b.x) / 2;
            result.y = (a.y + b.y) / 2;
            break;
    }

    clue->type = COORD;
    clue->u.cval = result;

    return result;
}

void p1(void)
{
    char buffer[BUFF_LEN];
    FILE *fp = fopen("data/day07.txt", "r");

    while (fgets(buffer, BUFF_LEN, fp) != NULL) {
        buffer[strlen(buffer) - 1] = '\0';
        Clue clue = parse_line(buffer);
        table_insert(&clue);
    }
    fclose(fp);

    Coords result = calc_coords("SHOVEL");
    printf("P1: %d,%d\n", result.x, result.y);
}

// n_coef because we are solving for both x and y coordinates in the rules
// so those are the last two columns of the matrixs
void gauss_jordan(double *a, int rows, int cols, int n_coef, double tol)
{
    int pr = 0; // next pivot row

    for (int pc = 0; pc < n_coef && pr < rows; pc++) {
        // 1. Partial pivot: largest abs(a[r][pc]) among unused rows pr..rows-1        
        int best = pr;
        for (int r = pr + 1; r < rows; r++) {
            if (fabs(a[r*cols + pc]) > fabs(a[best*cols + pc]))
                best = r;
        }

        if (fabs(a[best*cols + pc]) <= tol)
            continue; // if every entry is 0(ish), skip the row

        // 2. Swap the rows
        if (best != pr) {
            for (int c = 0; c < cols; c++) {
                double tmp = a[pr*cols + c];
                a[pr*cols + c] = a[best*cols + c];
                a[best*cols + c] = tmp;
            }
        }

        // 3. Normalize pivot row so pivot is 1
        double p = a[pr*cols + pc];
        for (int c = 0; c < cols; c++) {
            a[pr*cols + c] /= p;
        }

        // 4. Eliminate pc from every other row, above and below
        for (int r = 0; r < rows; r++) {
            if (r == pr)
                continue;
            double m = a[r*cols + pc];
            if (m == 0.0)
                continue; // matrix is sparse
            for (int c = 0; c < cols; c++)
                a[r*cols + c] -= m * a[pr*cols + c];
        }

        pr++;
    }
}

static int col_of(const char *name)
{
    return table_find(name)->u.colval.col;
}

void p2(void)
{
    memset(clues, 0, sizeof clues);
    
    FILE *fp = fopen("data/day07.txt", "r");
    char buffer[BUFF_LEN];

    // First we want to find out how many rows and columns we're going to need
    int rows = 0, cols = 0;
    while (fgets(buffer, BUFF_LEN, fp) != NULL) {
        buffer[strlen(buffer) - 1] = '\0';
        Clue clue = parse_line(buffer);
        
        // I'm going to reuse table to store the columns of the matrices
        // which is a bit of kludge but...
        if (!table_has_key(clue.name)) {
            Clue col = make_col(clue.name, cols++);
            table_insert(&col);    
        }

        switch (clue.type) {
            case REL:
                if (!table_has_key(clue.u.rval.name)) {
                    Clue col = make_col(clue.u.rval.name, cols++);
                    table_insert(&col);
                }                
                break;                
            case BETWEEN:
                if (!table_has_key(clue.u.bval.a)) {
                    Clue col = make_col(clue.u.bval.a, cols++);
                    table_insert(&col);
                }
                if (!table_has_key(clue.u.bval.b)) {
                    Clue col = make_col(clue.u.bval.b, cols++);
                    table_insert(&col);
                }
                break;
        }

        ++rows;
    }
    
    cols += 2; // For the RHSs of the equations for x and y
    int x_col = cols - 2;
    int y_col = cols - 1;

    double *matrix = calloc(cols * rows, sizeof *matrix);
    rewind(fp);
    int row = 0;
    while (fgets(buffer, BUFF_LEN, fp) != NULL) {
        buffer[strlen(buffer) - 1] = '\0';
        Clue clue = parse_line(buffer);
        
        switch (clue.type) {
            case COORD:
                matrix[row * cols + col_of(clue.name)] = 1;
                matrix[row * cols + x_col] = clue.u.cval.x;
                matrix[row * cols + y_col] = clue.u.cval.y;
                break;
            case REL:
                matrix[row * cols + col_of(clue.name)] = 1;
                matrix[row * cols + col_of(clue.u.rval.name)] = -1;
                matrix[row * cols + x_col] = clue.u.rval.x;
                matrix[row * cols + y_col] = clue.u.rval.y;
                break;                
            case BETWEEN:
                matrix[row * cols + col_of(clue.name)] = 2;
                matrix[row * cols + col_of(clue.u.bval.a)] = -1;
                matrix[row * cols + col_of(clue.u.bval.b)] = -1;                
                break;
        }

        ++row;
    }
    fclose(fp);

    double tolerance = 0.000000001;
    gauss_jordan(matrix, rows, cols, cols - 2, tolerance);

    int target_col = col_of("X");
    for (int r = 0; r < rows; r++) {
        if (fabs(matrix[r*cols + target_col] > tolerance)) {
            int x = (int)matrix[r*cols + cols - 2];
            int y = (int)matrix[r*cols + cols - 1];
            printf("P2: %d,%d\n", x, y);
        }
    }
}

int main(void)
{
    p1();
    p2();

    return 0;
}