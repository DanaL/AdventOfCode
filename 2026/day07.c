#include <stdio.h>
#include <string.h>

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
            printf("%d from %s\n", clue->u.rval.y, clue->u.rval.name);            
            break;
        case BETWEEN:
            printf("is between %s and %s\n", clue->u.bval.a, clue->u.bval.b);
            break;
        case COORD:
            printf("is at ");
            if (clue->u.cval.x > 0)
                putchar('+');
            printf("%d,", clue->u.cval.x);
            if (clue->u.cval.y > 0)
                putchar('+');
            printf("%d\n", clue->u.cval.y);
            break;

    }
    
}

int main(void)
{
    printf("hello, day 7?\n");
    char buffer[BUFF_LEN];
    FILE *fp = fopen("data/day07.txt", "r");

    while (fgets(buffer, BUFF_LEN, fp) != NULL) {
        buffer[strlen(buffer) - 1] = '\0';
        printf("%s\n", buffer);
    }
    fclose(fp);

    Clue clue =  { .name = "DDD" };
    clue.type = BETWEEN;

    Between b = { .a = "AAA", .b = "CFQ"};
    clue.u.bval = b;

    print_clue(&clue);

    return 0;
}