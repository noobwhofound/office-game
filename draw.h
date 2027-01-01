#include "levels.h"
#include <ncurses.h>

#ifndef DRAW_H
#define DRAW_H


extern char map[MAP_H][MAP_W];
extern const char MEMORY_TILES[];
extern int MEMORY_TILES_COUNT;
extern void clear_map(void);
extern void add_room(int y, int x, int h, int w);
extern int find_room(int level, int id);
extern void put_in_room(int level, int room, int y, int x, char c);
extern int max(int a, int b);
extern void place_till(int y1, int x1, int y2, int x2, char c);
void door_pos(int level, int room, int side, int pos, int *y, int *x, int *ny, int *nx);
extern void draw_corridor(int level, int roomA, int sideA, int posA, int roomB, int sideB, int posB, int bends, int y1, int x1, int y2, int x2);
extern void build_map(int level);
void draw_map(WINDOW *w_map);
extern int can_walk(int y, int x);





#endif