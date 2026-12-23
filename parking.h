#ifndef PARKING_H
#define PARKING_H
#include <stdio.h>
#include <string.h>
#define SLOTS 10
#define BLOCKS 3
#define MAXREC 100
#define DATAFILE "parking.txt"

union VehicleId { char regNo[16]; int passId; };
struct Vehicle { int idType; union VehicleId id; int type; }; /* idType 1=reg, 2=pass */
struct ParkingSlot { int number; int occupied; };
struct ParkingRecord { struct Vehicle v; int slot; int inMin; int outMin; int fee; };

extern struct ParkingSlot slots[SLOTS];
extern struct ParkingRecord records[MAXREC];
extern int recordCount;

int readInt(const char *msg, int lo, int hi);
int readTime(const char *msg);
void readVehicleId(struct Vehicle *v);
int sameId(const struct Vehicle *a, const struct Vehicle *b);
void printId(const struct Vehicle *v);
int findActive(const struct Vehicle *v);
void vehicleEntry(void);
void initSlots(void);
int allocateSlot(int block);
void freeSlot(struct ParkingSlot *s);
void displaySlots(void);
int calculateDuration(int inMin, int outMin);
int calculateParkingFee(int type, int minutes);
void printReceipt(const struct ParkingRecord *r);
void vehicleExit(void);
void saveRecords(void);
void loadRecords(void);
void dailyReport(void);
int countParked(void);
#endif
