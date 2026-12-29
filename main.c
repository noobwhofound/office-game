#include <ncurses.h>
#include "levels.h"         /* MAP_H, MAP_W, ROOMS, SPAWN, ... */
#include "levels_inoutput.h"
#include <stdlib.h>

#define LEVEL 0             /* "level 1" of the doc is 0 here */
#define TOP 2               /* the map starts at this row of the screen */

char map[MAP_H][MAP_W];

void clear_map(void)
{
    for (int y = 0; y < MAP_H; y++)
        for (int x = 0; x < MAP_W; x++)
            map[y][x] = ' ';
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
            else
                map[i][j] = '.';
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
        }
        return;
    }
    int mn = min(y1, y2);
    int mx = max(y1, y2);
    for (int i = mn; i <= mx; i++) {
        map[i][x1] = c;
    }
}

void door_pos(int level, int room, int side, int pos, int *y, int *x) {
    int r = find_room(level, room);
    int y_top = ROOMS[r][2];
    int x_left = ROOMS[r][3];
    int h = ROOMS[r][4];
    int w = ROOMS[r][5];

    if (side == UP)    { *y = y_top - 1;  *x = x_left + pos; }
    if (side == DOWN)  { *y = y_top + h;  *x = x_left + pos; }
    if (side == LEFT)  { *y = y_top + pos; *x = x_left - 1; }
    if (side == RIGHT) { *y = y_top + pos; *x = x_left + w; }
}

void draw_corridor(int level, int roomA, int sideA, int posA, int roomB, int sideB, int posB, int bends, int y1, int x1, int y2, int x2) {
    int y, x;
    door_pos(level, roomA, sideA, posA, &y, &x);

    if (bends) {
        place_till(y, x, y1, x1, '#');
        bends--;
        y = y1;
        x = x1;
    }
    if (bends) {
        place_till(y, x, y2, x2, '#');
        bends--;
        y = y2;
        x = x2;
    }

    int yb, xb;
    door_pos(level, roomB, sideB, posB, &yb, &xb);
    place_till(y, x, yb, xb, '#');
}


void build_map(int level)
{
    clear_map();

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
        }
    }

    for (int i = 0; i < NPC_COUNT; i++) 
        if (NPC[i][0] == level)
            put_in_room(level, NPC[i][1], NPC[i][2], NPC[i][3], NPC[i][4]);  

        
    for (int i = 0; i < CORRIDOR_COUNT; i++) {
        int y, x, r;
        if (CORRIDORS[i][0] == level) {
            draw_corridor(CORRIDORS[i][0], CORRIDORS[i][1], CORRIDORS[i][2], CORRIDORS[i][3], CORRIDORS[i][4], CORRIDORS[i][5], CORRIDORS[i][6], CORRIDORS[i][7], CORRIDORS[i][8], CORRIDORS[i][9], CORRIDORS[i][10], CORRIDORS[i][11]);
        }
    }     
}


void draw_map(void)
{
    for (int y = 0; y < MAP_H; y++)
        for (int x = 0; x < MAP_W; x++)
            mvaddch(TOP + y, x, map[y][x]);
}

int can_walk(int y, int x)
{
    return map[y][x] == '.' || map[y][x] == 'I';
}

int main(void)
{
    build_map(LEVEL);

    /* Kevin's first cell: corner of his room + place inside the room */
    int r = find_room(LEVEL, SPAWN[LEVEL][0]);
    int ky = ROOMS[r][2] + SPAWN[LEVEL][1];
    int kx = ROOMS[r][3] + SPAWN[LEVEL][2];
    int moves = 0;

    int input_count;
    int *inputs; 

    inputs = generate_inputs(LEVEL, &input_count);

    
    int taken = 0;              /* how many inputs are already picked up */

    int current = 0;            /* Kevin's number...                     */
    int has_number = 0;         /* ...but only if this is 1              */

    

    initscr();
    cbreak();
    noecho();
    curs_set(0);

    int key = 0;
    while (key != 'q') {
        erase();
        mvprintw(0, 0, "Moves: %d   (wasd = move, i = pick up, q = quit)", moves);
        if (has_number)
            mvprintw(1, 0, "Current: %d   Inputs left: %d", current, input_count - taken);
        else
            mvprintw(1, 0, "Current: _   Inputs left: %d", input_count - taken);
        draw_map();
        mvaddch(TOP + ky, kx, '@');     /* after the map, so he is on top */
        refresh();

        key = getch();

        int ny = ky, nx = kx;           /* where he wants to go */
        if (key == 'w') ny--;
        if (key == 's') ny++;
        if (key == 'a') nx--;
        if (key == 'd') nx++;

        if (key == 'w' || key == 'a' || key == 's' || key == 'd')
            moves++;                    /* counts even if a wall stops him */

        if (can_walk(ny, nx)) {
            ky = ny;
            kx = nx;
        }

        if (key == 'i' && map[ky][kx] == 'I' && taken < input_count) {
            current = inputs[taken];
            has_number = 1;
            taken++;
        }
    
        /* TODO (students): o, m, +, -, r, win and lose */
    }

    free(inputs);
    endwin();
    return 0;
}
