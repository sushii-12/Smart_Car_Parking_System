#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

/* Configuration */
#define MAX_BLOCKS 3
#define ROWS 4
#define COLS 5
#define MAX_LICENSE 20

/* ANSI Color Codes (safe, optional) */
#define RESET   "\033[0m"
#define RED     "\033[31m"
#define GREEN   "\033[32m"
#define YELLOW  "\033[33m"
#define CYAN    "\033[36m"
#define BOLD    "\033[1m"

/* Data Structures */
typedef struct {
    int occupied;
    char licensePlate[MAX_LICENSE];
    time_t entryTime;
    char vehicleType[15];
} ParkingSlot;

typedef struct {
    ParkingSlot slots[ROWS][COLS];
    char blockName;
} ParkingBlock;

/* Global Variables */
ParkingBlock parkingArea[MAX_BLOCKS];
int hourlyRate = 50;

/* Utility Functions */
void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

/* Initialize Parking System */
void initializeParking() {
    for (int b = 0; b < MAX_BLOCKS; b++) {
        parkingArea[b].blockName = 'A' + b;
        for (int i = 0; i < ROWS; i++) {
            for (int j = 0; j < COLS; j++) {
                parkingArea[b].slots[i][j].occupied = 0;
                parkingArea[b].slots[i][j].entryTime = 0;
                strcpy(parkingArea[b].slots[i][j].licensePlate, "");
                strcpy(parkingArea[b].slots[i][j].vehicleType, "");
            }
        }
    }
    printf(GREEN "Parking system initialized successfully.\n" RESET);
}

/* Header */
void displayHeader() {
    printf(BOLD CYAN "\n==============================================\n");
    printf("   SMART CAR PARKING MANAGEMENT SYSTEM\n");
    printf("==============================================\n" RESET);
}

/* Display Parking Layout */
void displayParking() {
    clearScreen();
    displayHeader();

    int occupiedCount = 0;
    int totalSlots = MAX_BLOCKS * ROWS * COLS;

    for (int b = 0; b < MAX_BLOCKS; b++) {
        printf(YELLOW "\nBlock %c\n" RESET, parkingArea[b].blockName);
        printf("----------------------------------------------\n");

        for (int i = 0; i < ROWS; i++) {
            for (int j = 0; j < COLS; j++) {
                if (parkingArea[b].slots[i][j].occupied) {
                    printf(RED "[X] " RESET);
                    occupiedCount++;
                } else {
                    printf(GREEN "[ ] " RESET);
                }
            }
            printf("\n");
        }
    }

    printf("\nOccupied: %d | Available: %d | Total: %d\n",
           occupiedCount, totalSlots - occupiedCount, totalSlots);
}

/* Find Nearest Slot */
void findNearestSlot() {
    for (int b = 0; b < MAX_BLOCKS; b++) {
        for (int i = 0; i < ROWS; i++) {
            for (int j = 0; j < COLS; j++) {
                if (!parkingArea[b].slots[i][j].occupied) {
                    printf(GREEN "Available Slot -> Block %c, Row %d, Column %d\n" RESET,
                           parkingArea[b].blockName, i + 1, j + 1);
                    return;
                }
            }
        }
    }
    printf(RED "Parking is full.\n" RESET);
}

/* Park Vehicle */
void parkCar() {
    char block;
    int r, c;
    char license[MAX_LICENSE], type[15];

    printf("\nEnter Block (A-C): ");
    scanf(" %c", &block);
    block = (block >= 'a') ? block - 32 : block;

    int b = block - 'A';
    if (b < 0 || b >= MAX_BLOCKS) {
        printf(RED "Invalid block.\n" RESET);
        return;
    }

    printf("Enter Row (1-%d): ", ROWS);
    scanf("%d", &r);
    printf("Enter Column (1-%d): ", COLS);
    scanf("%d", &c);

    r--; c--;

    if (r < 0 || r >= ROWS || c < 0 || c >= COLS ||
        parkingArea[b].slots[r][c].occupied) {
        printf(RED "Invalid or occupied slot.\n" RESET);
        return;
    }

    printf("Enter License Plate: ");
    scanf("%s", license);
    printf("Enter Vehicle Type: ");
    scanf("%s", type);

    parkingArea[b].slots[r][c].occupied = 1;
    strcpy(parkingArea[b].slots[r][c].licensePlate, license);
    strcpy(parkingArea[b].slots[r][c].vehicleType, type);
    parkingArea[b].slots[r][c].entryTime = time(NULL);

    printf(GREEN "Vehicle parked successfully.\n" RESET);
}

/* Remove Vehicle */
void removeCar() {
    char block;
    int r, c;

    printf("\nEnter Block (A-C): ");
    scanf(" %c", &block);
    block = (block >= 'a') ? block - 32 : block;

    int b = block - 'A';
    if (b < 0 || b >= MAX_BLOCKS) {
        printf(RED "Invalid block.\n" RESET);
        return;
    }

    printf("Enter Row: ");
    scanf("%d", &r);
    printf("Enter Column: ");
    scanf("%d", &c);

    r--; c--;

    if (!parkingArea[b].slots[r][c].occupied) {
        printf(RED "Slot already empty.\n" RESET);
        return;
    }

    time_t exitTime = time(NULL);
    double hours = difftime(exitTime, parkingArea[b].slots[r][c].entryTime) / 3600.0;
    int fee = (hours < 1) ? hourlyRate : (int)(hours * hourlyRate);

    printf("\nVehicle: %s\n", parkingArea[b].slots[r][c].licensePlate);
    printf("Duration: %.2f hours\n", hours);
    printf("Fee: Rs %d\n", fee);

    parkingArea[b].slots[r][c].occupied = 0;
    strcpy(parkingArea[b].slots[r][c].licensePlate, "");
    strcpy(parkingArea[b].slots[r][c].vehicleType, "");
}

/* Search Vehicle */
void searchVehicle() {
    char license[MAX_LICENSE];
    printf("\nEnter License Plate: ");
    scanf("%s", license);

    for (int b = 0; b < MAX_BLOCKS; b++) {
        for (int i = 0; i < ROWS; i++) {
            for (int j = 0; j < COLS; j++) {
                if (parkingArea[b].slots[i][j].occupied &&
                    strcmp(parkingArea[b].slots[i][j].licensePlate, license) == 0) {
                    printf(GREEN "Found at Block %c, Row %d, Column %d\n" RESET,
                           parkingArea[b].blockName, i + 1, j + 1);
                    return;
                }
            }
        }
    }
    printf(RED "Vehicle not found.\n" RESET);
}

/* Statistics */
void displayStatistics() {
    int occupied = 0;
    for (int b = 0; b < MAX_BLOCKS; b++)
        for (int i = 0; i < ROWS; i++)
            for (int j = 0; j < COLS; j++)
                if (parkingArea[b].slots[i][j].occupied)
                    occupied++;

    printf("\nTotal Slots: %d\n", MAX_BLOCKS * ROWS * COLS);
    printf("Occupied: %d\n", occupied);
    printf("Available: %d\n", (MAX_BLOCKS * ROWS * COLS) - occupied);
}

/* Main */
int main() {
    int choice;
    initializeParking();

    do {
        displayHeader();
        printf("\n1. Park Vehicle");
        printf("\n2. Remove Vehicle");
        printf("\n3. Display Parking");
        printf("\n4. Find Nearest Slot");
        printf("\n5. Search Vehicle");
        printf("\n6. View Statistics");
        printf("\n7. Exit");
        printf("\n\nEnter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: parkCar(); break;
            case 2: removeCar(); break;
            case 3: displayParking(); break;
            case 4: findNearestSlot(); break;
            case 5: searchVehicle(); break;
            case 6: displayStatistics(); break;
            case 7: printf("Exiting...\n"); break;
            default: printf("Invalid choice.\n");
        }

        if (choice != 7) {
            printf("\nPress Enter to continue...");
            getchar(); getchar();
        }

    } while (choice != 7);

    return 0;
}
