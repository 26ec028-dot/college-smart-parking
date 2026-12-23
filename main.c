/* Module 1: main menu and vehicle entry */
#include <stdlib.h>
#include <ctype.h>
#include "parking.h"

struct ParkingRecord records[MAXREC];
int recordCount = 0;

static void readLine(char *s, int n) {
    if (!fgets(s, n, stdin)) exit(0);
    if (!strchr(s, '\n')) { int c; while ((c = getchar()) != '\n' && c != EOF) ; }
    s[strcspn(s, "\n")] = '\0';
}
int readInt(const char *msg, int lo, int hi) {
    char s[32], extra; int x;
    for (;;) {
        printf("%s", msg); readLine(s, sizeof s);
        if (sscanf(s, "%d %c", &x, &extra) == 1 && x >= lo && x <= hi) return x;
        printf("Invalid input. Enter %d to %d.\n", lo, hi);
    }
}
int readTime(const char *msg) {
    char s[32], extra; int h, m;
    for (;;) {
        printf("%s (HH:MM): ", msg); readLine(s, sizeof s);
        if (sscanf(s, "%d:%d %c", &h, &m, &extra) == 2 && h >= 0 && h < 24 && m >= 0 && m < 60)
            return h * 60 + m;
        printf("Invalid time.\n");
    }
}
void readVehicleId(struct Vehicle *v) {
    v->idType = readInt("ID type (1.Reg number 2.Pass ID): ", 1, 2);
    if (v->idType == 2) { v->id.passId = readInt("Pass ID (1-9999): ", 1, 9999); return; }
    for (;;) {
        char s[32]; int i, ok;
        printf("Reg number (no spaces): "); readLine(s, sizeof s);
        ok = strlen(s) >= 4 && strlen(s) < 16;
        for (i = 0; ok && s[i]; i++) {
            if (!isalnum((unsigned char)s[i])) ok = 0;
            s[i] = (char)toupper((unsigned char)s[i]);
        }
        if (ok) { strcpy(v->id.regNo, s); return; }
        printf("Use 4 to 15 letters and digits.\n");
    }
}
int sameId(const struct Vehicle *a, const struct Vehicle *b) {
    if (a->idType != b->idType) return 0;
    return a->idType == 1 ? strcmp(a->id.regNo, b->id.regNo) == 0 : a->id.passId == b->id.passId;
}
void printId(const struct Vehicle *v) {
    if (v->idType == 1) printf("%s", v->id.regNo);
    else printf("PASS-%d", v->id.passId);
}
int findActive(const struct Vehicle *v) {
    register int i;
    for (i = 0; i < recordCount; i++)
        if (records[i].outMin < 0 && sameId(&records[i].v, v)) return i;
    return -1;
}
void vehicleEntry(void) {
    struct ParkingRecord r;
    int block;
    if (recordCount == MAXREC) { printf("Record book is full.\n"); return; }
    memset(&r, 0, sizeof r);
    readVehicleId(&r.v);
    if (findActive(&r.v) >= 0) { printf("Vehicle is already parked.\n"); return; }
    r.v.type = readInt("Type (1.Two-wheeler 2.Car): ", 1, 2);
    block = readInt("Going to (1.CSE 2.Library 3.Admin): ", 1, BLOCKS);
    r.inMin = readTime("Entry time");
    r.outMin = -1;
    r.slot = allocateSlot(block - 1);
    if (r.slot < 0) { printf("Parking is full.\n"); return; }
    records[recordCount++] = r;
    saveRecords();
    printf("Allotted slot %d (nearest free slot)\n", r.slot);
}
int main(void) {
    int choice;
    initSlots();
    loadRecords();
    do {
        printf("\n=== COLLEGE SMART PARKING ===\n1.Vehicle entry\n2.Vehicle exit\n3.Slot map\n4.Daily report\n5.Quit\n");
        choice = readInt("Choice: ", 1, 5);
        if (choice == 1) vehicleEntry();
        else if (choice == 2) vehicleExit();
        else if (choice == 3) displaySlots();
        else if (choice == 4) dailyReport();
    } while (choice != 5);
    return 0;
}
