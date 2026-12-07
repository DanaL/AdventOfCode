#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <math.h>

#define BUFF_LEN 1024
#define TABLE_SIZE 20000

typedef struct {
    int row_one;
    int col_one;
    int row_two;
    int col_two;
    int row_three;
    int col_three;
    int row_2026;
    int col_2026;
} Coords;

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

void p1(Entry **table, int width, int *corner1, int *corner2)
{
    *corner1 = -1;
    for (size_t j = 0; j < TABLE_SIZE; j++) {
        if (table[j] && table[j]->count == 2) {
            *corner1 = j;
            break;
        }
    }

    int *d1 = init_distance_table();
    bfs(table, *corner1, d1, width);

    *corner2 = -1;
    for (size_t j = 0; j < TABLE_SIZE; j++) {
        if (d1[j] == width - 1 && table[j]->count == 2) {
            *corner2 = j;
            break;
        }
    }

    int *d2 = init_distance_table();
    bfs(table, *corner2, d2, width);

    for (size_t j = 0; j < TABLE_SIZE; j++) {
        if (table[j] && table[j]->count == 4 && d1[j] == width - 1 && d2[j] == width - 1) {
            printf("P1: %lu\n", j);
        }
    }
}

void find_row_col(int width, int g[width][width], int n, int *row, int *col)
{
    for (int r = 0; r < width; r++) {
        for (int c = 0; c < width; c++) {
            if (g[r][c] == n) {
                *row = r;
                *col = c;
                return;
            }
        }
    }
}

bool correct_orientation(Coords c)
{
    return c.col_one < c.col_two && c.col_one < c.col_three && c.row_two < c.row_one && c.row_three > c.row_one;
}

void rotate(Coords in, Coords *out, int width)
{
    out->row_one = in.col_one;
    out->col_one = width - 1 - in.row_one;

    out->row_two = in.col_two;
    out->col_two = width - 1 - in.row_two;

    out->row_three = in.col_three;
    out->col_three = width - 1 - in.row_three;

    out->row_2026 = in.col_2026;
    out->col_2026 = width - 1 - in.row_2026;
}

void flip_horizontal(Coords *out, int middle)
{
    out->row_one = middle - (out->row_one - middle);
    out->col_one = out->col_one;

    out->row_two = middle - (out->row_two - middle);
    out->col_two = out->col_two;

    out->row_three = middle - (out->row_three - middle);
    out->col_three = out->col_three;

    out->row_2026 = middle - (out->row_2026 - middle);
    out->col_2026 = out->col_2026;
}

#define ROW(dA, dB, n) ((dA + dB - (n - 1)) / 2)
#define COL(da, db, n) ((da -db + n + 1) / 2)
void p2(Entry **table, int width, int corner1, int corner2)
{
    int *dist1 = init_distance_table();
    bfs(table, corner1, dist1, width * 2);
    int *dist2 = init_distance_table();
    bfs(table, corner2, dist2, width * 2);

    int matrix[width][width];
    int n = dist1[corner2];
    for (size_t j = 0; j < TABLE_SIZE; j++) {
        if (!table[j])
            continue;
        int row = ROW(dist1[table[j]->v], dist2[table[j]->v], n);
        int col = COL(dist1[table[j]->v], dist2[table[j]->v], n);
        matrix[row][col] = table[j]->v;
    }

    Coords coords;
    find_row_col(width, matrix, 1, &coords.row_one, &coords.col_one);
    find_row_col(width, matrix, 2, &coords.row_two, &coords.col_two);
    find_row_col(width, matrix, 3, &coords.row_three, &coords.col_three);
    find_row_col(width, matrix, 2026, &coords.row_2026, &coords.col_2026);

    for (int j = 0; j < 4; j++) {
        Coords transformed;
        rotate(coords, &transformed, width);

        coords = transformed;
        if (correct_orientation(transformed))
            break;
        flip_horizontal(&transformed, width / 2);
        if (correct_orientation(transformed)) {
            coords = transformed;
            break;
        }
    }

    int row_delta = 47 - coords.row_one;
    int col_delta = 30 - coords.col_one;

    coords.row_2026 += row_delta;
    coords.col_2026 += col_delta;
    printf("P2: %d,%d\n", coords.row_2026, coords.col_2026);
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

    int corner1, corner2;
    p1(table, width, &corner1, &corner2);
    p2(table, width, corner1, corner2);

    return 0;
}
