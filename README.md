# College Smart Parking System

A console application in C that manages two-wheeler and car parking on campus.

## Problem
Finding a free parking space takes time, and manual registers are slow and error-prone.

## Features
- Allots the free slot nearest to the CSE block, Library or Admin block
- Identifies vehicles by registration number or parking pass ID
- Calculates hourly fees and prints a receipt
- Shows a slot map and daily report
- Saves records in a file

## How to run
    gcc -Wall -Wextra -std=c99 main.c slots.c billing.c records.c -o park
    ./park

On Windows, type park.exe or .\park to run it. In Dev-C++, create a console project and add all .c files and parking.h.

## Team
| Module | Member |
|---|---|
| Main menu and vehicle entry | BAVESHVARAN P |
| Slot management | DHAYANAND B |
| Exit and billing | LAKSHANA PRANIKA NP |
| File handling and reports | VANISRI P |

## Limitations
10 slots, 100 records and same-day parking only. Delete parking.txt to start a new day.
