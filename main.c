#include <ncurses.h>
#include "levels.h"         /* MAP_H, MAP_W, ROOMS, SPAWN, ... */
#include "levels_inoutput.h"
#include <stdlib.h>
#include <math.h>

#define LEVEL 3             /* "level 1" of the doc is 0 here */
#define TOP 4               /* the map starts at this row of the screen */

const char WALKABLE_TILES[] = {'#', '.', 'I', 'O', '0', '1', '2', '3', '4', '5', '6', '7', '8', '9', 'A', 'B', 'C', 'D', 'E', 'F'};
const int WALKABLE_TILES_COUNT = sizeof(WALKABLE_TILES) / sizeof(WALKABLE_TILES[0]);

const char MEMORY_TILES[] = {'0', '1', '2', '3', '4', '5', '6', '7', '8', '9', 'A', 'B', 'C', 'D', 'E', 'F'};
const int MEMORY_TILES_COUNT = sizeof(MEMORY_TILES) / sizeof(MEMORY_TILES[0]);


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
    for (int i = 0; i < WALKABLE_TILES_COUNT; i++) {
        if (map[y][x] == WALKABLE_TILES[i]) return 1;
    }
    return 0;
}

int main(void)
{
    int memory_numbers[20];
    int memory_has_number[20] = {0};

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

    int output_count;
    int *outputs;
    outputs = generate_outputs(LEVEL, inputs, input_count, &output_count);

    int outputed = 0;

    int points = 50;

    initscr();
    cbreak();
    noecho();
    curs_set(0);

    int key = 0;
    while (key != 'q') {
        erase();
        mvprintw(0, 0, "%s   Task: %s", LEVEL_NAME[LEVEL], LEVEL_TASK[LEVEL]);
        mvprintw(1, 0, "Moves: %d   (wasd = move, i = pick up, q = quit)", moves);
        if (has_number)
            mvprintw(2, 0, "Current: %d   Inputs left: %d", current, input_count - taken);
        else
            mvprintw(2, 0, "Current: _   Inputs left: %d", input_count - taken);
        points = 50 + (10 * outputed) - (moves / 20);
        mvprintw(3, 0, "Points: %d   Outputs: %d / %d", points, outputed, output_count);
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

        else if (key == 'o' && map[ky][kx] == 'O') {
            if (outputs[outputed] == current) {
                outputed++;
            }
            else {
                erase();
                mvprintw(MAP_H / 2, (MAP_W - 9) / 2, "You Lost!");
                refresh();
                break;
            }
        }

        else if (key == 'm') {
            for (int i = 0; i < MEMORY_TILES_COUNT; i++) {
                if (MEMORY_TILES[i] == map[ky][kx]) {
                    if (has_number) {
                        memory_numbers[i] = current;
                        memory_has_number[i] = 1;
                    }
                    break;
                }
            }
        }

        else if (key == '+') {
            for (int i = 0; i < MEMORY_TILES_COUNT; i++) {
                if (MEMORY_TILES[i] == map[ky][kx]) { 
                    if (has_number && memory_has_number[i]) 
                        current += memory_numbers[i];
                    break;
                }
            }
        }

        else if (key == '-') {
            for (int i = 0; i < MEMORY_TILES_COUNT; i++) {
                if (MEMORY_TILES[i] == map[ky][kx]) { 
                    if (has_number && memory_has_number[i]) 
                        current -= memory_numbers[i];
                    break;
                }
            }
        }
                
            
         

        if (points < 0) {
            erase();
            mvprintw(MAP_H / 2, (MAP_W - 9) / 2, "You Lost!");
            refresh();
            break;
        }

        if (outputed == output_count) {
            erase();
            mvprintw(MAP_H / 2, (MAP_W - 8) / 2, "You Won!");
            refresh();
            break;
        }
    
    }

    getch();
    free(inputs);
    endwin();
    return 0;
}
