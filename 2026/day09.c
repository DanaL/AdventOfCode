#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>
#include <inttypes.h>

#define BUFF_LEN 1024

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

void print_board(Board board)
{
    for (int r = 0; r < board.height; r++) {
        for (int c = 0; c < board.width; c++) {
            printf("%c", board.tiles[r * board.width + c]);
        }
        putchar('\n');
    }
}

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

int main(void)
{
    Board board = load_board();
    p1(board);

    free(board.tiles);

    return 0;
}
