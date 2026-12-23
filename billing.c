/* Module 3: exit and billing */
#include "parking.h"

int calculateDuration(int inMin, int outMin) { return outMin - inMin; }

int calculateParkingFee(int type, int minutes) {
    int hours = (minutes + 59) / 60;      /* part hour counts as full */
    int first = (type == 1) ? 10 : 20;
    int extra = (type == 1) ? 5 : 10;
    if (hours < 1) hours = 1;
    return first + (hours - 1) * extra;
}
void printReceipt(const struct ParkingRecord *r) {
    static int receiptNo = 0;             /* keeps value between calls */
    printf("\n----- RECEIPT %d -----\nVehicle : ", ++receiptNo);
    printId(&r->v);
    printf("\nSlot    : %d\nDuration: %d min\nFee     : Rs %d\n",
           r->slot, calculateDuration(r->inMin, r->outMin), r->fee);
}
void vehicleExit(void) {
    struct Vehicle v;
    struct ParkingRecord *r;
    int i, out;
    memset(&v, 0, sizeof v);
    readVehicleId(&v);
    i = findActive(&v);
    if (i < 0) { printf("Vehicle not found.\n"); return; }
    r = &records[i];
    for (;;) {
        out = readTime("Exit time");
        if (out >= r->inMin) break;
        printf("Exit cannot be before entry.\n");
    }
    r->outMin = out;
    r->fee = calculateParkingFee(r->v.type, calculateDuration(r->inMin, out));
    freeSlot(&slots[r->slot - 1]);
    saveRecords();
    printReceipt(r);
}
