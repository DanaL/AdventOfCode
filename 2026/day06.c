#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <math.h>

#define BUFF_LEN 1024
#define TABLE_SIZE 20000

typedef struct {
    int v;
    int count;
    int n[4];
} Entry;

Entry* parse_entry(char *s)
{
    char *p = s;
    char *endptr;

    Entry *e = malloc(sizeof(Entry));
    e->count = 0;

    for (;;) {
        int n = strtol(p, &endptr, 10);
        if (endptr == p)
            break;

        if (*endptr == '-')
            e->v = n;
        else
            e->n[e->count++] = n;

        p = endptr + 1;
    }

    return e;
}

void append(Entry* e, int v)
{
    for (size_t j = 0; j < e->count; j++) {
        if (e->n[j] == v)
            return;
    }

    e->n[e->count++] = v;
}

void connect_nodes(Entry** table, const Entry *e)
{
    for (size_t j = 0; j < e->count; j++) {
        // if the table entry for the connect nodes doesn't exist yet, create it
        int other_no = e->n[j];
        if (table[other_no] == nullptr) {
            table[other_no] = malloc(sizeof(Entry));
            table[other_no]->v = other_no;
            table[other_no]->count = 0;
        }

        append(table[other_no], e->v);
    }
}

void bfs(Entry **table, int start, int *distances, int width)
{
   int q[TABLE_SIZE * 2];
   int head = 0, tail = 0;
   q[tail++] = start;

   distances[start] = 0;

   while (head < tail) {
        int n = q[head++];
        Entry *curr = table[n];

        if (distances[curr->v] >= width)
            continue;

        for (int j = 0; j < curr->count; j++) {
            int x = curr->n[j];
            if (distances[x] < 0) {
                distances[x] = distances[curr->v] + 1;
                q[tail++] = x;
            }
        }
    }
}

int* init_distance_table(void)
{
    int *d = malloc(TABLE_SIZE * sizeof(int));
    for (size_t j = 0; j < TABLE_SIZE; j++)
        d[j] = -1;

    return d;
}

int main(void)
{
    Entry* table[TABLE_SIZE];
    for (size_t j = 0; j < TABLE_SIZE; j++)
        table[j] = nullptr;

    char buffer[BUFF_LEN];
    FILE *fp = fopen("data/day06.txt", "r");

    while (fgets(buffer, BUFF_LEN, fp) != NULL) {
        buffer[strlen(buffer) - 1] = '\0';

        Entry *e = parse_entry(buffer);
        connect_nodes(table, e);

        int node_no = e->v;
        if (table[node_no] == nullptr) {
            table[e->v] = e;
        }
        else {
            for (int j = 0; j < e->count; j++)
                append(table[node_no], e->n[j]);
            free(e);
        }
    }

    int count = 0;
    for (size_t j = 0; j < TABLE_SIZE; j++) {
        if (table[j] != nullptr) {
            ++count;
        }
    }

    int width = (int)sqrt(count);

    int corner = -1;
    for (size_t j = 0; j < TABLE_SIZE; j++) {
        if (table[j] && table[j]->count == 2) {
            corner = j;
            break;
        }
    }

    int *d1 = init_distance_table();
    bfs(table, corner, d1, width);

    int corner2 = -1;
    for (size_t j = 0; j < TABLE_SIZE; j++) {
        if (d1[j] == width - 1 && table[j]->count == 2) {
            corner2 = j;
            break;
        }
    }

    int *d2 = init_distance_table();
    bfs(table, corner2, d2, width);

    for (size_t j = 0; j < TABLE_SIZE; j++) {
        if (table[j] && table[j]->count == 4 && d1[j] == width - 1 && d2[j] == width - 1) {
            printf("P1: %lu\n", j);
        }
    }

    return 0;
}
