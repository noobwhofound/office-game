#include <ncurses.h>
#include "levels.h"         /* MAP_H, MAP_W, ROOMS, SPAWN, ... */
#include "levels_inoutput.h"


const char MEMORY_TILES[] = {'0', '1', '2', '3', '4', '5', '6', '7', '8', '9', 'A', 'B', 'C', 'D', 'E', 'F'};
int MEMORY_TILES_COUNT = 0;


char map[MAP_H][MAP_W];
int walkable[MAP_H][MAP_W];

void clear_map(void)
{
    for (int y = 0; y < MAP_H; y++)
        for (int x = 0; x < MAP_W; x++) {
            map[y][x] = ' ';
            walkable[y][x] = 0;
        }
}

/* (y, x) is the top-left FLOOR cell, h and w are the floor size.
 * The walls are one cell around the floor.                        */
void add_room(int y, int x, int h, int w)
{
    for (int i = y - 1; i <= y + h; i++) {
        for (int j = x - 1; j <= x + w; j++) {
            if (i == y - 1 || i == y + h)
                map[i][j] = '-';
            else if (j == x - 1 || j == x + w)
                map[i][j] = '|';
            else {
                map[i][j] = '.';
                walkable[i][j] = 1;
            }
        }
    }
}

/* which row of ROOMS is room `id` of `level`? */
int find_room(int level, int id)
{
    for (int i = 0; i < ROOM_COUNT; i++)
        if (ROOMS[i][0] == level && ROOMS[i][1] == id)
            return i;
    return -1;
}

/* (y, x) is inside the room, so we add the corner of the room */
void put_in_room(int level, int room, int y, int x, char c)
{
    int r = find_room(level, room);
    map[ROOMS[r][2] + y][ROOMS[r][3] + x] = c;
}

int max(int a, int b) {
    return (a > b) ? a : b;
}

void place_till(int y1, int x1, int y2, int x2, char c) {
    if (y1 == y2) {
        int mn = min(x1, x2);
        int mx = max(x1, x2);
        for (int i = mn; i <= mx; i++) {
            map[y1][i] = c;
            walkable[y1][i] = 1;
        }
        return;
    }
    int mn = min(y1, y2);
    int mx = max(y1, y2);
    for (int i = mn; i <= mx; i++) {
        map[i][x1] = c;
        walkable[i][x1] = 1;
    }
}

void door_pos(int level, int room, int side, int pos, int *y, int *x, int *ny, int *nx) {
    int r = find_room(level, room);
    int y_top = ROOMS[r][2];
    int x_left = ROOMS[r][3];
    int h = ROOMS[r][4];
    int w = ROOMS[r][5];

    if (side == UP)    { *y = y_top - 1;  *x = x_left + pos; *ny = *y - 1; *nx = *x; }
    if (side == DOWN)  { *y = y_top + h;  *x = x_left + pos; *ny = *y + 1; *nx = *x; }
    if (side == LEFT)  { *y = y_top + pos; *x = x_left - 1; *ny = *y ; *nx = *x - 1; }
    if (side == RIGHT) { *y = y_top + pos; *x = x_left + w; *ny = *y ; *nx = *x + 1; }
}

void draw_corridor(int level, int roomA, int sideA, int posA, int roomB, int sideB, int posB, int bends, int y1, int x1, int y2, int x2) {
    int y, x, ny, nx;
    door_pos(level, roomA, sideA, posA, &y, &x, &ny, &nx);
    map[y][x] = '#';
    walkable[y][x] = 1;

    if (bends) {
        place_till(ny, nx, y1, x1, '#');
        bends--;
        ny = y1;
        nx = x1;
    }
    if (bends) {
        place_till(ny, nx, y2, x2, '#');
        bends--;
        ny = y2;
        nx = x2;
    }

    int yb, xb, nyb, nxb;
    door_pos(level, roomB, sideB, posB, &yb, &xb, &nyb, &nxb);
    map[yb][xb] = '#';
    walkable[yb][xb] = 1;
    place_till(ny, nx, nyb, nxb, '#');
}


void build_map(int level)
{
    clear_map();
    MEMORY_TILES_COUNT = 0;

    for (int i = 0; i < ROOM_COUNT; i++)
        if (ROOMS[i][0] == level)
            add_room(ROOMS[i][2], ROOMS[i][3], ROOMS[i][4], ROOMS[i][5]);

    put_in_room(level, INPUT[level][0], INPUT[level][1], INPUT[level][2], 'I');
    put_in_room(level, OUTPUT[level][0], OUTPUT[level][1], OUTPUT[level][2], 'O');

    for (int i = 0; i < MEMORY_COUNT; i++) {
        if (MEMORY[i][0] == level) {
            char c;
            if (MEMORY[i][1] > 9)
                c = MEMORY[i][1] + 'A' - 10;
            else
                c = MEMORY[i][1] + '0';
            put_in_room(level, MEMORY[i][2], MEMORY[i][3], MEMORY[i][4], c);
            MEMORY_TILES_COUNT++;
        }
    }

    for (int i = 0; i < NPC_COUNT; i++) {
        if (NPC[i][0] == level) {
            put_in_room(level, NPC[i][1], NPC[i][2], NPC[i][3], NPC[i][4]);
            int rr = find_room(level, NPC[i][1]);
            int yy = ROOMS[rr][2] + NPC[i][2];
            int xx = ROOMS[rr][3] + NPC[i][3];
            walkable[yy][xx] = 0;
        }
    }

    for (int i = 0; i < CORRIDOR_COUNT; i++) {
        if (CORRIDORS[i][0] == level) {
            draw_corridor(CORRIDORS[i][0], CORRIDORS[i][1], CORRIDORS[i][2], CORRIDORS[i][3],
                          CORRIDORS[i][4], CORRIDORS[i][5], CORRIDORS[i][6], CORRIDORS[i][7],
                          CORRIDORS[i][8], CORRIDORS[i][9], CORRIDORS[i][10], CORRIDORS[i][11]);
        }
    }
}


void draw_map(WINDOW *w_map)
{
    for (int y = 0; y < MAP_H; y++) {
        for (int x = 0; x < MAP_W; x++) {
            char c = map[y][x];
            chtype attr = COLOR_PAIR(2);   /* default: white on dark gray */

            switch (c) {
                case '.':
                case ' ': attr = COLOR_PAIR(2); break;
                case '-':
                case '|': attr = COLOR_PAIR(4); break;
                case '#': attr = COLOR_PAIR(7); break;
                case 'I': attr = COLOR_PAIR(8); break;
                case 'O': attr = COLOR_PAIR(9); break;
                default: {
                    int is_desk = 0;
                    for (int i = 0; i < MEMORY_TILES_COUNT; i++) {
                        if (c == MEMORY_TILES[i]) {
                            is_desk = 1;
                            break;
                        }
                    }
                    attr = (is_desk) ? COLOR_PAIR(5) : COLOR_PAIR(6);
                    break;
                }
            }

            mvwaddch(w_map, y + 1, x + 1, (chtype)c | attr);
        }
    }
}

int can_walk(int y, int x)
{
    if (y < 0 || y >= MAP_H || x < 0 || x >= MAP_W) return 0;
    return walkable[y][x];
}