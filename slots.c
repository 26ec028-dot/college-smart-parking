/* Module 2: slot management */
#include "parking.h"

struct ParkingSlot slots[SLOTS];

/* distance in metres from each block to each slot */
static const int distance[BLOCKS][SLOTS] = {
    {10, 15, 20, 25, 30, 40, 50, 60, 70, 80},   /* CSE */
    {60, 50, 40, 30, 10, 15, 25, 35, 45, 55},   /* Library */
    {90, 80, 70, 60, 50, 40, 30, 20, 15, 10}    /* Admin */
};

void initSlots(void) {
    register int i;
    for (i = 0; i < SLOTS; i++) { slots[i].number = i + 1; slots[i].occupied = 0; }
}
int allocateSlot(int block) {
    register int i;
    int best = -1;
    for (i = 0; i < SLOTS; i++)
        if (!slots[i].occupied && (best < 0 || distance[block][i] < distance[block][best]))
            best = i;
    if (best < 0) return -1;
    slots[best].occupied = 1;
    return slots[best].number;
}
void freeSlot(struct ParkingSlot *s) { s->occupied = 0; }
void displaySlots(void) {
    auto int i;
    printf("\nSlot map ( [X] occupied, [ ] free )\n");
    for (i = 0; i < SLOTS; i++) {
        printf("%2d[%c] ", slots[i].number, slots[i].occupied ? 'X' : ' ');
        if (i % 5 == 4) printf("\n");
    }
    printf("Free: %d of %d\n", SLOTS - countParked(), SLOTS);
}
int countParked(void) {
    register int i;
    int n = 0;
    for (i = 0; i < SLOTS; i++) n += slots[i].occupied;
    return n;
}
