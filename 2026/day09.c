#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>
#include <inttypes.h>
#include <stdbool.h>

#define NUM_TILES 6
static char tiles[] = { '|', '-', 'F', 'L', 'J', '7' };

typedef struct {
    uint8_t n; uint8_t s; uint8_t e; uint8_t w;
} Constraints;

#define BUFF_LEN 1024

#define UNKNOWN 0
#define ON 1
#define OFF 2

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

uint8_t exits_for_tile(char t)
{
    switch (t) {
        case '|': return NORTH | SOUTH;
        case '-': return EAST | WEST;
        case '7': return WEST | SOUTH;
        case 'J': return WEST | NORTH;
        case 'F': return SOUTH | EAST;
        case 'L': return NORTH | EAST;
        default: return NONE;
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

static const uint8_t cardinals[] = { NORTH, SOUTH, EAST, WEST };

uint8_t opposite(uint8_t dir)
{
    switch (dir) {
        case NORTH: return SOUTH;
        case SOUTH: return NORTH;
        case EAST: return WEST;
        case WEST: return EAST;
    }
}

uint8_t exit_for_dir(Board b, int r, int c, uint8_t dir)
{
    char tile = tile_at(b, r, c);
    if (tile == '\0')
        return OFF;
    else if (tile == '.')
        return UNKNOWN;

    if (dir == NORTH) {
        switch (tile) {
            case '|':
            case 'J':
            case 'L':
                return ON;
        }
    }
    else if (dir == SOUTH) {
        switch (tile) {
            case '|':
            case 'F':
            case '7':
                return ON;
        }
    }
    else if (dir == WEST) {
        switch (tile) {
            case '-':
            case 'J':
            case '7':
                return ON;
        }
    }
    else if (dir == EAST) {
        switch (tile) {
            case '-':
            case 'F':
            case 'L':
                return ON;
        }
    }

    return OFF;
}

bool fits_constraints(char tile, Constraints constraints)
{
    switch (tile) {
        case '-':
            if (constraints.n == ON || constraints.s == ON)
                return false;
            if (constraints.e == OFF || constraints.w == OFF)
                return false;
            break;
        case '|':
            if (constraints.n == OFF || constraints.s == OFF)
                return false;
            if (constraints.e == ON || constraints.w == ON)
                return false;
            break;
        case 'F':
            if (constraints.n == ON || constraints.w == ON)
                return false;
            if (constraints.e == OFF || constraints.s == OFF)
                return false;
            break;
        case 'L':
            if (constraints.s == ON || constraints.w == ON)
                return false;
            if (constraints.n == OFF || constraints.e == OFF)
                return false;
            break;
        case 'J':
            if (constraints.s == ON || constraints.e == ON)
                return false;
            if (constraints.n == OFF || constraints.w == OFF)
                return false;
            break;
        case '7':
            if (constraints.n == ON || constraints.e == ON)
                return false;
            if (constraints.s == OFF || constraints.w == OFF)
                return false;
            break;
    }

    return true;
}

Constraints calc_constraints(Board b, int r, int c)
{
    Constraints con = { .n = UNKNOWN, .s = UNKNOWN, .e = UNKNOWN, .w = UNKNOWN };
    uint8_t d = exit_for_dir(b, r - 1, c, SOUTH);
    if (d != UNKNOWN)
        con.n = d;
    d = exit_for_dir(b, r + 1, c, NORTH);
    if (d != UNKNOWN)
        con.s = d;
    d = exit_for_dir(b, r, c - 1, EAST);
    if (d != UNKNOWN)
        con.w = d;
    d = exit_for_dir(b, r, c + 1, WEST);
    if (d != UNKNOWN)
        con.e = d;
        
    return con;
}

void step(int *r, int *c, uint8_t dir) {
    switch (dir) {
        case NORTH: *r -= 1; break;
        case SOUTH: *r += 1; break;
        case EAST: *c += 1; break;
        case WEST: *c -=1; break;
    }
}

// Floodfill to check for isolated sections of circuit that can happen 
// while trying paths
bool all_connected(Board b, int sr, int sc, int open_tiles)
{
    size_t n = (size_t)b.height * b.width;
    bool *seen = calloc(n, 1);
    int *q = malloc(n * sizeof(int));
    int head = 0, tail = 0, reached = 0;

    q[tail++] = sr * b.width + sc;
    seen[sr * b.width + sc] = true;

    while (head < tail) {
        int idx = q[head++];
        int r = idx / b.width;
        int c = idx % b.width;
        ++reached;

        for (int k = 0; k < 4; k++) {
            uint8_t d = cardinals[k];
            int nr = r, nc = c;
            step(&nr, &nc, d);
            if (tile_at(b, nr, nc) == '\0')
                continue;
            int nidx = nr * b.width + nc;
            if (seen[nidx])
                continue;
            if (exit_for_dir(b, r, c, d) == OFF)
                continue;
            if (exit_for_dir(b, nr, nc, opposite(d)) == OFF)
                continue;
            seen[nidx] = true;
            q[tail++] = nidx;
        }
    }

    free(seen);
    free(q);

    return reached == open_tiles;
}

// Fill in any '.' that has only one legal placement
bool propagate(Board b)
{
    bool changed;
    do {
        changed = false;
        for (int r = 0; r < b.height; r++) {
            for (int c = 0; c < b.width; c++) {
                if (b.tiles[r * b.width + c] != '.')
                    continue;
                Constraints cons = calc_constraints(b, r, c);
                int count = 0; char only = 0;
                for (int j = 0; j < NUM_TILES; j++) {
                    if (fits_constraints(tiles[j], cons)) { 
                        ++count; 
                        only = tiles[j]; 
                    }
                }

                if (count == 0)
                    return false;
                if (count == 1) {
                    b.tiles[r * b.width + c] = only;
                    changed = true;
                }
            }
        }
    } 
    while (changed);

    return true;
}

void solve_p2(Board board, int start_row, int start_col, uint8_t dir, int open_tiles) 
{
    //print_board(board);
    //putchar('\n');
    
    // We arrive in the function on a placed tile, now follow the circuit as 
    // far as we can. Three possibilities:
    //
    // 1) We return to the start and visited tiles == open tiles. Hurrah! Done!
    // 2) We return to the start and visited < open tiles. We made a local loop :(
    // 3) We reach a . tile. Check constraints. If there's only one option, place it
    //      and keep going. More then one, branch and recurse on each.
    int r = start_row, c = start_col, visited = 0;
    char tile = '\0';
    do {
        int nr = r, nc = c;
        step(&nr, &nc, dir);
        // Is the next move valid? Ie., have we drawn our way into a dead end?
        if (exit_for_dir(board, nr, nc, opposite(dir)) == OFF)
            return;
        r = nr;
        c = nc;
        ++visited;

        tile = tile_at(board, r, c);
        if (tile == '.')
            break;
        
        uint8_t exits = exits_for_tile(tile);
        if ((exits & dir) != dir) {
            // We need to turn
            dir = exits & ~opposite(dir);
        }

        if (r == start_row && c == start_col) {
            if (visited != open_tiles)
                return;
            uint64_t p2 = print_time(board);
            printf("P2: %" PRIu64 "\n", p2);
            exit(0);
        }
    }
    while (true);

    if (!all_connected(board, r, c, open_tiles))
        return;

    // Okay, we are at a . tile, so figure out what constraints it has 
    // and what connections will be valid from it
    Constraints cons = calc_constraints(board, r, c);
    size_t n = (size_t)board.height * board.width;
    Board next = { .height = board.height, .width = board.width, .tiles = malloc(n) };
    for (int j = 0; j < NUM_TILES; j++) {
        if (fits_constraints(tiles[j], cons)) {       
            memcpy(next.tiles, board.tiles, n);                 
            next.tiles[r * next.width + c] = tiles[j];
            if (!propagate(next))
                continue;
            uint8_t next_dir = dir;
            uint8_t exits = exits_for_tile(tiles[j]);
            if ((exits & dir) != dir) {
                next_dir = exits & ~opposite(dir);
            }

            solve_p2(next, r, c, next_dir, open_tiles);
        }
    }
    free(next.tiles);
}

void p2(Board board)
{
    int open_tiles = 0;
    for (int i = 0; i < board.height * board.width; i++) {
        if (board.tiles[i] != '#')
            ++open_tiles;
    }
    
    int start_row = -1, start_col = -1;
    for (int j = 0; j < board.height * board.width; j++) {
        if (board.tiles[j] != '.' && board.tiles[j] != '#') {
            start_row = j / board.width;
            start_col = j % board.width;
            break;
        }
    }

    // Just need to pick a valid starting dir; I don't think which
    // really matters
    char t = tile_at(board, start_row, start_col);
    uint8_t dir = NONE;
    switch (t) {
        case '-': dir = EAST; break;
        case '|': dir = SOUTH; break;
        case 'F': dir = EAST; break;
        case '7': dir = SOUTH; break;
        case 'J': dir = WEST; break;
        case 'L': dir = NORTH; break;
    }

    solve_p2(board, start_row, start_col, dir, open_tiles);
}

int main(void)
{
    Board board = load_board();
   
    p1(board);    
    p2(board);

    free(board.tiles);

    return 0;
}
