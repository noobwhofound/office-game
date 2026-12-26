#ifndef LEVELS_H
#define LEVELS_H

/* ------------------------------------------------------------------
 * Map area: cells (0, 0) .. (MAP_H - 1, MAP_W - 1), order (y, x),
 * origin at the top-left, same as ncurses.
 * Everything is numbered from 0: levels, rooms, memory cells.
 * ------------------------------------------------------------------ */
#define MAP_H 27
#define MAP_W 66

#define LEVEL_COUNT 7

/* Limits */
#define MAX_MEMORY    16    /* memory cells in one level, M0 .. MF       */
#define MAX_NAME_LEN  32    /* length of a level name, including '\0'    */
#define MAX_TASK_LEN  128   /* length of a task text, including '\0'     */
#define MAX_BENDS     2     /* bend points in one corridor               */

/* Sides of a room, used for doors */
#define UP    0
#define DOWN  1
#define LEFT  2
#define RIGHT 3

/* Name and task text of each level */
static const char LEVEL_NAME[LEVEL_COUNT][MAX_NAME_LEN] = {
    "Pilot",
    "Booze Cruise",
    "The Surplus",
    "Product Recall",
    "Gossip",
    "Office Olympics",
    "The Fire"
};

static const char LEVEL_TASK[LEVEL_COUNT][MAX_TASK_LEN] = {
    "Deliver every input unchanged.",
    "For each pair (a, b), deliver a + b.",
    "The first input is k. For each next input x, deliver x + k.",
    "For each input x, deliver -x.",
    "The inputs are a and b. Deliver a, b, a + b, a + 2b, 2a + 3b.",
    "For each pair (a, b), deliver a - b, then b - a.",
    "Deliver all the inputs in reverse order."
};

/* One per level: {room, y, x}   (y, x) inside the room */
static const int SPAWN[LEVEL_COUNT][3]  = { {0, 4, 5}, {0, 2, 2}, {3, 3, 3}, {0, 3, 3}, {3, 1, 4}, {0, 1, 9}, {0, 2, 8} };
static const int INPUT[LEVEL_COUNT][3]  = { {0, 4, 3}, {0, 1, 2}, {3, 2, 3}, {0, 2, 3}, {3, 2, 4}, {0, 2, 9}, {0, 2, 10} };
static const int OUTPUT[LEVEL_COUNT][3] = { {0, 5, 34}, {1, 4, 16}, {2, 4, 13}, {2, 0, 12}, {1, 3, 9}, {3, 1, 12}, {2, 2, 2} };

/* Rooms: {level, id, y, x, h, w}
 * (y, x): map coordinates of the top-left FLOOR cell.
 * h, w  : floor size only; the walls are one cell around it.
 * ROOM_COUNT is the number of rows in the whole table (all levels).  */
static const int ROOMS[][6] = {
    /* level, id, y, x, h, w */
    { 0, 0,  8, 14, 10, 38 },   /* main */

    { 1, 0,  3,  4,  7, 18 },   /* recep */
    { 1, 1, 15, 38,  7, 20 },   /* acc */

    { 2, 0,  2,  3,  5, 14 },   /* mich */
    { 2, 1,  1, 40,  4, 16 },   /* break */
    { 2, 2, 16, 44,  6, 17 },   /* acc */
    { 2, 3, 15,  6,  7, 16 },   /* bull */

    { 3, 0, 18,  3,  5, 14 },   /* recep */
    { 3, 1,  2, 20,  7, 14 },   /* bull */
    { 3, 2,  2, 40, 20, 22 },   /* conf */

    { 4, 0,  2,  3,  6, 15 },   /* kitch */
    { 4, 1,  9, 26,  7, 18 },   /* hub */
    { 4, 2,  2, 52,  4, 11 },   /* ryan */
    { 4, 3, 19,  3,  5, 16 },   /* recep */

    { 5, 0,  2,  3,  5, 13 },   /* recep */
    { 5, 1, 10, 22,  6, 18 },   /* bull */
    { 5, 2,  2, 47,  6, 15 },   /* sales */
    { 5, 3, 20,  3,  4, 16 },   /* acc */
    { 5, 4, 21, 34,  3, 24 },   /* conf */

    { 6, 0,  9,  3,  5, 12 },   /* recep */
    { 6, 1,  2, 26,  8, 16 },   /* archive */
    { 6, 2,  9, 51,  5, 12 },   /* acc */
    { 6, 3, 21, 22,  3, 20 },   /* bull */
};
static const int ROOM_COUNT = sizeof(ROOMS) / sizeof(ROOMS[0]);

/* Corridors: {level, roomA, sideA, posA, roomB, sideB, posB, bends, y1, x1, y2, x2}
 * A door is (room, side, pos): pos is 0..w-1 on UP/DOWN, 0..h-1 on LEFT/RIGHT.
 * The corridor starts at the cell just outside door A, goes through the
 * bend points (map coordinates) in order and ends at the cell just
 * outside door B. Consecutive points share a row or a column.
 * Unused bend slots are 0.                                            */
#define CORRIDOR_FIELDS (8 + 2 * MAX_BENDS)
static const int CORRIDORS[][CORRIDOR_FIELDS] = {
    /* level, roomA, sideA, posA, roomB, sideB, posB, bends, y1, x1, y2, x2 */

    { 1, 0, RIGHT,  3, 1, UP   ,  5, 1,  6, 43,  0,  0 },

    { 2, 0, RIGHT,  2, 1, LEFT ,  2, 2,  4, 28,  3, 28 },
    { 2, 1, DOWN , 10, 2, UP   ,  6, 0,  0,  0,  0,  0 },
    { 2, 3, UP   ,  5, 0, DOWN ,  8, 0,  0,  0,  0,  0 },

    { 3, 0, UP   ,  6, 1, LEFT ,  3, 1,  5,  9,  0,  0 },
    { 3, 1, RIGHT,  2, 2, LEFT ,  2, 0,  0,  0,  0,  0 },
    { 3, 0, RIGHT,  3, 2, LEFT , 19, 0,  0,  0,  0,  0 },

    { 4, 0, RIGHT,  4, 1, UP   ,  3, 1,  6, 29,  0,  0 },
    { 4, 1, RIGHT,  1, 2, LEFT ,  2, 2, 10, 48,  4, 48 },
    { 4, 2, DOWN ,  2, 3, DOWN ,  8, 1, 25, 54,  0,  0 },

    { 5, 0, DOWN ,  4, 3, UP   ,  4, 0,  0,  0,  0,  0 },
    { 5, 0, RIGHT,  2, 1, UP   ,  4, 1,  4, 26,  0,  0 },
    { 5, 2, DOWN , 10, 4, UP   , 20, 2, 14, 57, 14, 54 },
    { 5, 4, LEFT ,  1, 3, RIGHT,  2, 0,  0,  0,  0,  0 },

    { 6, 0, UP   ,  9, 1, LEFT ,  2, 1,  4, 12,  0,  0 },
    { 6, 1, RIGHT,  6, 2, LEFT ,  2, 2,  8, 46, 11, 46 },
    { 6, 0, DOWN ,  6, 3, LEFT ,  1, 1, 22,  9,  0,  0 },
    { 6, 2, DOWN ,  4, 3, RIGHT,  1, 1, 22, 55,  0,  0 },
};
static const int CORRIDOR_COUNT = sizeof(CORRIDORS) / sizeof(CORRIDORS[0]);

/* Memory cells: {level, index, room, y, x}   index 0 .. MAX_MEMORY-1 */
static const int MEMORY[][5] = {
    /* level, index, room, y, x */

    { 1, 0, 0,  5,  5 },
    { 1, 1, 1,  1, 12 },

    { 2, 0, 3,  5,  4 },
    { 2, 1, 1,  2,  6 },

    { 3, 0, 2,  1,  5 },

    { 4, 0, 0,  1,  3 },
    { 4, 1, 2,  2,  8 },

    { 5, 0, 1,  3,  9 },
    { 5, 1, 2,  3,  7 },

    { 6, 0, 1,  2,  6 },
    { 6, 1, 1,  2,  7 },
    { 6, 2, 1,  2,  8 },
    { 6, 3, 1,  3,  6 },
    { 6, 4, 1,  3,  7 },
    { 6, 5, 1,  3,  8 },
    { 6, 6, 1,  4,  6 },
    { 6, 7, 1,  4,  7 },
    { 6, 8, 1,  4,  8 },
    { 6, 9, 2,  0,  4 },
    { 6, 10, 3,  1, 10 },
};
static const int MEMORY_COUNT = sizeof(MEMORY) / sizeof(MEMORY[0]);

/* NPCs: {level, room, y, x, ch}   ch: the character to show */
/* M Michael, D Dwight, J Jim, S Stanley, P Phyllis, A Andy, G Angela,
 * Q Oscar, H Meredith, C Creed, K Kelly, T Toby, R Ryan, E Erin,
 * Y Darryl                                                            */
static const int NPC[][5] = {
    /* level, room, y, x, ch */
    { 0, 0,  2, 12, 'M' },
    { 0, 0,  7, 24, 'R' },
    { 0, 0,  1, 28, 'D' },

    { 1, 0,  3, 16, 'D' },
    { 1, 0,  1,  9, 'J' },
    { 1, 1,  3,  6, 'G' },

    { 2, 0,  0,  2, 'M' },
    { 2, 3,  2, 10, 'S' },
    { 2, 1,  1, 12, 'H' },
    { 2, 2,  1,  3, 'G' },

    { 3, 2,  0, 14, 'G' },
    { 3, 2,  5,  4, 'J' },
    { 3, 2,  9, 15, 'S' },
    { 3, 2, 14,  8, 'D' },
    { 3, 1,  3,  6, 'H' },

    { 4, 0,  4, 10, 'H' },
    { 4, 1,  1,  4, 'J' },
    { 4, 1,  5, 13, 'S' },
    { 4, 2,  0,  3, 'R' },
    { 4, 3,  0, 12, 'E' },

    { 5, 0,  0,  3, 'E' },
    { 5, 1,  1,  4, 'J' },
    { 5, 1,  4, 14, 'S' },
    { 5, 2,  1, 11, 'D' },
    { 5, 4,  1, 10, 'T' },
    { 5, 3,  0,  6, 'G' },

    { 6, 0,  0,  3, 'R' },
    { 6, 1,  6,  2, 'C' },
    { 6, 1,  0, 12, 'D' },
    { 6, 2,  4,  8, 'Q' },
    { 6, 2,  1, 10, 'G' },
    { 6, 3,  0,  4, 'Y' },
};
static const int NPC_COUNT = sizeof(NPC) / sizeof(NPC[0]);

#endif
