#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>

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

#define REL 0
#define COORD 1
#define BETWEEN 2

typedef struct {
    char name[NAME_LEN];
    int type;
    union {
        Relative rval;
        Coords cval;
        Between bval;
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

void print_clue(const Clue *clue)
{
    printf("%s: ", clue->name);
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

// This is the case where we have a rule like:
//   FOO is +17,-161 from BAR
// and we we have co-ords for FOO but not BAR. So, BAR will be:
//    BAR.x = FOO.x - 17
//    BAR.y = FOO.y - (-161)
void reverse_lookup_rel(const char *clue_name, char *rel_name)
{
    // I assume at this point the FOO part of 'FOO is +17,-161 from BAR'
    // must have been resolved?
    // Clue *clue = table_find(clue_name);    
    // Coords coords = clue->u.cval;

    // Clue rel;
    // strcpy(rel.name, rel_name);
    // rel.type == COORD;
    //rel.u.cval.x = coords.x - coords->u.rval.x;
}

Coords calc_coords(const char *name)
{
    printf("%s\n", name);
    Clue *clue = table_find(name);
    if (!clue) {
        fprintf(stderr, "Unknown clue '%s'\n", name);
        exit(1);
    }
    print_clue(clue);

    if (clue->type == COORD)
        return clue->u.cval;

    Coords result;
    switch (clue->type) {
        case REL:
            Relative rel = clue->u.rval;
             if (!table_has_key(rel.name)) {
                printf("%s not found!\n", rel.name);
                printf(" based off of %s %d\n", name, table_has_key(name));
                //reverse_lookup_rel(clue->name, rel.name)
             }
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

int main(void)
{
    char buffer[BUFF_LEN];
    FILE *fp = fopen("data/day07.txt", "r");

    while (fgets(buffer, BUFF_LEN, fp) != NULL) {
        buffer[strlen(buffer) - 1] = '\0';
        Clue clue = parse_line(buffer);
        table_insert(&clue);
    }
    fclose(fp);

    //Coords result = calc_coords("SHOVEL");
    //printf("P1: %d,%d\n", result.x, result.y);
    
    
    // DDB is between VDQTGB and QK
    Coords result = calc_coords("KVBBCC");
    printf("KVBBCC %d,%d\n", result.x, result.y);
    //result = calc_coords("VDQTGB");
    //printf("VDQTGB %d,%d\n", result.x, result.y);


    // result = calc_coords("HKFWTW");
    // printf("HKFWTW %d,%d\n", result.x, result.y);

    // result = calc_coords("HN");
    // printf("HN %d,%d\n", result.x, result.y);
    // result = calc_coords("CM");
    // printf("CM %d,%d\n", result.x, result.y);

    return 0;
}