#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>
#include <inttypes.h>
#include <stdbool.h>

#define BUFF_LEN 1024

#define UNKNOWN 0
#define ON 1
#define OFF 2

typedef struct {
    int on;
    int off;
    int unknown;
} EdgesFound;

typedef struct {
    uint8_t *h;
    uint8_t *v;
    int height, width;
} Edges;

#define NONE  0b0000
#define NORTH 0b0001
#define SOUTH 0b0010
#define EAST  0b0100
#define WEST  0b1000

typedef struct {
    char *tiles;
    int height;
    int width;
} Board;

Board load_board(void)
{
    FILE *fp = fopen("data/day09.txt", "r");
    char buffer[BUFF_LEN];

    int rows = 0, cols;
    while (fgets(buffer, BUFF_LEN, fp)) {
        int len = strlen(buffer);
        buffer[len - 1] = '\0';
        cols = len - 1;
        ++rows;
    }

    Board board = { .tiles = malloc(rows * cols), .height = rows, .width = cols };

    rewind(fp);

    char *c = board.tiles;
    while (fgets(buffer, BUFF_LEN, fp)) {
        memcpy(c, buffer, board.width);
        c += board.width;
    }

    fclose(fp);

    if (board.tiles[0] == '.')
        board.tiles[0] = 'F';
    if (board.tiles[board.width - 1] == '.')
        board.tiles[board.width - 1] = '7';
    if (board.tiles[board.width * (board.height - 1)] == '.')
        board.tiles[board.width * (board.height - 1)] = 'L';
    if (board.tiles[board.width * board.height - 1] == '.')
        board.tiles[board.width * board.height - 1] = 'J';

    return board;
}

char exits_to_tile(uint8_t exits)
{
    switch (exits) {
        case NORTH | SOUTH: return '|';
        case EAST | WEST: return '-';
        case NORTH | EAST: return 'L';
        case NORTH | WEST: return 'J';
        case SOUTH | WEST: return '7';
        case SOUTH | EAST: return 'F';
        default: return '\0';
    }
}

char tile_at(Board board, int row, int col)
{
    if (row < 0 || row >= board.height || col < 0 || col >= board.width)
        return '\0';

    return board.tiles[row * board.width + col];
}

void print_board(Board board)
{
    for (int r = 0; r < board.height; r++) {
        for (int c = 0; c < board.width; c++) {
            char ch = tile_at(board, r, c);
            switch (ch) {
                case 'F': fputs("┌", stdout); break;
                case '7': fputs("┐", stdout); break;
                case 'L': fputs("└", stdout); break;
                case 'J': fputs("┘", stdout); break;
                case '|': fputs("│", stdout); break;
                case '-': fputs("─", stdout); break;
                default:  putchar(ch);        break;
            }
        }
        putchar('\n');
    }
}

void set_tile(Board board, int row, int col, char ch)
{
    board.tiles[row * board.width + col] = ch;
}

uint8_t adj_damaged(Board board, int row, int col)
{
    uint8_t dmg = NONE;
    if (tile_at(board, row - 1, col) == '.')
        dmg |= NORTH;
    if (tile_at(board, row + 1, col) == '.')
        dmg |= SOUTH;
    if (tile_at(board, row, col + 1) == '.')
        dmg |= EAST;
    if (tile_at(board, row, col - 1) == '.')
        dmg |= WEST;

    return dmg;
}

uint8_t possible_exists(Board board, int row, int col)
{
    uint8_t exits = NONE;

    char n = tile_at(board, row - 1, col);
    if (n == '|' || n == '7' || n == 'F')
        exits |= NORTH;
    char s = tile_at(board, row + 1, col);
    if (s == '|' || s == 'J' || s == 'L')
        exits |= SOUTH;
    char e = tile_at(board, row, col + 1);
    if (e == '-' || e == '7' || e == 'J')
        exits |= EAST;
    char w = tile_at(board, row, col - 1);
    if (w == '-' || w == 'F' || w == 'L')
        exits |= WEST;

    if (exits == NORTH || exits == SOUTH || exits == WEST || exits == EAST || exits == NONE)
        exits |= adj_damaged(board, row, col);

    return exits;
}

int sweep(Board board)
{
    int changed = 0;

    for (int r = 0; r < board.height; r++) {
        for (int c = 0; c < board.width; c++) {
            if (tile_at(board, r, c) == '.') {
                char replacement = exits_to_tile(possible_exists(board, r, c));
                if (replacement != '\0') {
                    set_tile(board, r, c, replacement);
                    ++changed;
                }
            }
        }
    }

    return changed;
}

uint64_t print_time(Board board)
{
    uint64_t ms = 0;
    for (int r = 0; r < board.height; r++) {
        for (int c = 0; c < board.width; c++) {
            int mult = 1 + r + 1000 *c;
            switch (tile_at(board, r, c)) {
                case '|': 
                    ms += 2 * mult;
                    break;
                case '-':
                    ms += 3 * mult;
                    break;
                case 'F':
                    ms += 5 * mult;
                    break;
                case '7':
                    ms += 7 * mult;
                    break;
                case 'L':
                    ms += 11 * mult;
                    break;
                case 'J':
                    ms += 13 * mult;
                    break;
            }
        }
    }

    return ms;
}

void p1(Board board)
{
    int changed = 0;
    do
    {
        changed = sweep(board);
    } 
    while (changed > 0);
    
    uint64_t p1 = print_time(board);
    printf("P1: %" PRIu64 "\n", p1);
}

uint8_t tile_to_exits(char t)
{
    switch (t) {
        case '|': return NORTH | SOUTH;
        case '-': return EAST | WEST;
        case '7': return WEST | SOUTH;
        case 'F': return EAST | SOUTH;
        case 'L': return NORTH | EAST;
        case 'J': return NORTH | WEST;
        default: return NONE;
    }
}

uint8_t *edge_at(Edges e, int r, int c, uint8_t dir)
{
    switch (dir) {
        case EAST: return c < e.width - 1 ? &e.h[r * (e.width - 1) + c] : NULL;
        case WEST: return c > 0 ? &e.h[r * (e.width - 1) + c - 1] : NULL;
        case SOUTH: return r < e.height - 1 ? &e.v[r * e.width + c] : NULL;
        case NORTH: return r > 0 ? &e.v[(r - 1) * e.width + c] : NULL;
    }

    return NULL;
}

bool set_edge(Edges e, int r, int c, uint8_t dir, uint8_t state)
{
    uint8_t *p = edge_at(e, r, c, dir);
    if (!p)
        return state == OFF;
    if (*p != UNKNOWN && *p != state)
        return false;
    *p = state;
    return true;
}

static const uint8_t cardinals[] = { NORTH, SOUTH, EAST, WEST };

EdgesFound count_edges(Edges edges, int r, int c)
{
    EdgesFound found = { .on = 0, .off = 0, .unknown = 0 };

    for (int d = 0; d < 4; d++) {
        uint8_t *e = edge_at(edges, r, c, cardinals[d]);
        if (!e)
            continue;
        if (*e == ON) ++found.on;
        else if (*e == OFF) ++found.off;
        else if (*e == UNKNOWN) ++found.unknown;
    }
    
    return found;
}

void print_edges_count(Edges edges, int r, int c)
{
    EdgesFound found = count_edges(edges, r, c);

    printf("(%d,%d): %d on, %d off, %d unknown\n", r, c, found.on, found.off, found.unknown);
}

uint8_t opposite(uint8_t dir)
{
    switch (dir) {
        case NORTH: return SOUTH;
        case SOUTH: return NORTH;
        case EAST: return WEST;
        case WEST: return EAST;
    }
}

void step(int *r, int *c, uint8_t dir) {
    switch (dir) {
        case NORTH: *--r; break;
        case SOUTH: *++r; break;
        case EAST: *++c; break;
        case WEST: *--c; break;
    }
}

bool walk_loop(Board board, Edges edges, int open_count) 
{
    int start_r = -1, start_c = -1;
    for (int i = 0; i < board.height * board.width; i++) {
        if (board.tiles[i] != '#') {
            start_r = i / board.width;
            start_c = i % board.width;
            break;
        }
    }

    int r = start_r, c = start_c, visited = 0;
    uint8_t came_from = NONE;
    do {
        if (tile_at(board, r, c) == '#' || count_edges(edges, r, c).on != 2)
            return false;
        if (++visited > open_count)
            return false;
        for (int d = 0; d < 4; d++) {
            uint8_t dir = cardinals[d];
            if (dir == came_from)
                continue;
            uint8_t *e = edge_at(edges, r, c, dir);
            if (e && *e == ON) {
                step(&r, &c, dir);
                came_from = opposite(dir);
                break;
            }
        }
    }
    while (!(r == start_r && c == start_c));

    return visited == open_count;
}

bool propogate(Edges edges)
{
    // for (int r = 0; r < edges.height; r++) {
    //     for (int c = 0; c < edges.width; c++) {
    //         EdgesFound found = count_edges(edges, r, c);
    //         printf("%d %d: on: %d  off: %d  unknown: %d\n", r, c, found.on, found.off, found.unknown);

    //         if (found.on == 2)
    //             continue;
    //         uint8_t *exits = exits_at()
    //         for (int d = 0; d < 4; d++) {
    //             uint8_t state = (exits & cardinals[d] ? ON : OFF);
    //             if (!set_edge(edges, r, c, cardinals[d], state))
    //                 fprintf(stderr, "Conflict at (%d,%d)\n", r, c);
    //         }
    //         // char t = tile_at(board, r, c);
    //         // if (t == '.')
    //         //     continue;
    //         // uint8_t exits = (t == '#') ? NONE : tile_to_exits(t);
    //         // for (int d = 0; d < 4; d++) {
    //         //     uint8_t state = (exits & cardinals[d] ? ON : OFF);
    //         //     if (!set_edge(edges, r, c, cardinals[d], state))
    //         //         fprintf(stderr, "Conflict at (%d,%d)\n", r, c);
    //         // }
    //     }
    // }

    return true;
}

bool solve(Board board, Edges edges, int open_count, int start_row, int start_col)
{
    EdgesFound found = count_edges(edges, start_row, start_col);
    printf("%d,%d: on: %d   off: %d   unknown: %d\n", start_row, start_col, found.on, found.off, found.unknown);
}

void p2(Board board)
{    
    Edges edges = { .height = board.height, .width = board.width};
    edges.h = calloc(board.height * (board.width - 1), sizeof(*edges.h));
    edges.v = calloc((board.height - 1) * board.width, sizeof(*edges.v));

    int start_row = -1, start_col = -1;
    for (int r = 0; r < board.height; r++) {
        for (int c = 0; c < board.width; c++) {
            char t = tile_at(board, r, c);
            if (t == '.') {
                if (start_row == -1 && start_col == -1) {
                    start_row = r;
                    start_col = c;
                }
                continue;
            }
                
            uint8_t exits = (t == '#') ? NONE : tile_to_exits(t);
            for (int d = 0; d < 4; d++) {
                uint8_t state = (exits & cardinals[d] ? ON : OFF);
                !set_edge(edges, r, c, cardinals[d], state);
            }
        }
    }
    
    printf("%d %d\n", start_row, start_col);
    int open_tiles = 0;
    for (int i = 0; i < board.height * board.width; i++) {
        if (board.tiles[i] != '#')
            ++open_tiles;
    }
        
    printf("%d\n", open_tiles);
    solve(board, edges, open_tiles, start_row, start_col);
    // for (int d = 0; d < 4; d++) {
    //     uint8_t *edge = edge_at(edges, 1, 4, cardinals[d]);
    //     printf("edge: %d\n", *edge);
    // }
    //propogate(edges);

    //EdgesFound res = count_edges(edges, 1, 4);
    //printf("%d %d\n", res.on, res.unknown);
}

int main(void)
{
    Board board = load_board();
   
    p1(board);
    print_board(board);
    p2(board);

    free(board.tiles);

    return 0;
}
