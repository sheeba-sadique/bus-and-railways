
#include <stdio.h>
#include <string.h>
#include "bus.h"

#define BUS_FILE "data/buses.txt"

typedef struct
{
    int id;
    char name[50];
    char source[50];
    char destination[50];
    char time[10];
    float fare;
    int totalSeats;
    int availableSeats;
} Bus;

void addBus(void)
{
    Bus b;
    FILE *fp = fopen(BUS_FILE, "a");

    if (fp == NULL)
    {
        printf("Unable to open bus file.\n");
        return;
    }

    printf("\nEnter Bus ID: ");
    scanf("%d", &b.id);

    printf("Enter Bus Name (no spaces): ");
    scanf("%49s", b.name);

    printf("Enter Source (no spaces): ");
    scanf("%49s", b.source);

    printf("Enter Destination (no spaces): ");
    scanf("%49s", b.destination);

    printf("Enter Departure Time (HH:MM): ");
    scanf("%9s", b.time);

    printf("Enter Ticket Fare: ");
    scanf("%f", &b.fare);

    printf("Enter Total Seats: ");
    scanf("%d", &b.totalSeats);

    if (b.id <= 0 || b.fare < 0 || b.totalSeats <= 0)
    {
        printf("Invalid bus details.\n");
        fclose(fp);
        return;
    }

    b.availableSeats = b.totalSeats;

    fprintf(fp, "%d|%s|%s|%s|%s|%.2f|%d|%d\n",
            b.id, b.name, b.source, b.destination,
            b.time, b.fare, b.totalSeats, b.availableSeats);

    fclose(fp);
    printf("Bus added successfully!\n");
}

void displayBuses(void)
{
    Bus b;
    FILE *fp = fopen(BUS_FILE, "r");

    if (fp == NULL)
    {
        printf("No bus records found.\n");
        return;
    }

    printf("\n========== AVAILABLE BUSES ==========\n");

    while (fscanf(fp,
           "%d|%49[^|]|%49[^|]|%49[^|]|%9[^|]|%f|%d|%d\n",
           &b.id, b.name, b.source, b.destination,
           b.time, &b.fare, &b.totalSeats,
           &b.availableSeats) == 8)
    {
        printf("\nBus ID: %d\n", b.id);
        printf("Name: %s\n", b.name);
        printf("Route: %s to %s\n", b.source, b.destination);
        printf("Departure: %s\n", b.time);
        printf("Fare: %.2f\n", b.fare);
        printf("Available Seats: %d\n", b.availableSeats);
    }

    fclose(fp);
}

void searchBus(void)
{
    Bus b;
    int id, found = 0;

    FILE *fp = fopen(BUS_FILE, "r");

    if (fp == NULL)
    {
        printf("No bus records found.\n");
        return;
    }

    printf("Enter Bus ID to search: ");
    scanf("%d", &id);

    while (fscanf(fp,
           "%d|%49[^|]|%49[^|]|%49[^|]|%9[^|]|%f|%d|%d\n",
           &b.id, b.name, b.source, b.destination,
           b.time, &b.fare, &b.totalSeats,
           &b.availableSeats) == 8)
    {
        if (b.id == id)
        {
            printf("\nBus Found!\n");
            printf("Name: %s\n", b.name);
            printf("Route: %s to %s\n", b.source, b.destination);
            printf("Time: %s\n", b.time);
            printf("Fare: %.2f\n", b.fare);
            printf("Available Seats: %d\n", b.availableSeats);
            found = 1;
            break;
        }
    }

    if (!found)
        printf("Bus not found.\n");

    fclose(fp);
}

int checkBusSeats(int busId, int seats)
{
    Bus b;
    FILE *fp = fopen(BUS_FILE, "r");

    if (fp == NULL)
        return 0;

    while (fscanf(fp,
           "%d|%49[^|]|%49[^|]|%49[^|]|%9[^|]|%f|%d|%d\n",
           &b.id, b.name, b.source, b.destination,
           b.time, &b.fare, &b.totalSeats,
           &b.availableSeats) == 8)
    {
        if (b.id == busId)
        {
            fclose(fp);
            return seats > 0 && b.availableSeats >= seats;
        }
    }

    fclose(fp);
    return 0;
}

int updateBusSeats(int busId, int seats)
{
    Bus b;
    int found = 0;

    FILE *fp = fopen(BUS_FILE, "r");
    FILE *temp = fopen("data/buses_temp.txt", "w");

    if (fp == NULL || temp == NULL)
    {
        if (fp != NULL) fclose(fp);
        if (temp != NULL) fclose(temp);
        return 0;
    }

    while (fscanf(fp,
           "%d|%49[^|]|%49[^|]|%49[^|]|%9[^|]|%f|%d|%d\n",
           &b.id, b.name, b.source, b.destination,
           b.time, &b.fare, &b.totalSeats,
           &b.availableSeats) == 8)
    {
        if (b.id == busId)
        {
            int updated = b.availableSeats - seats;

            if (updated < 0 || updated > b.totalSeats)
            {
                fclose(fp);
                fclose(temp);
                remove("data/buses_temp.txt");
                return 0;
            }

            b.availableSeats = updated;
            found = 1;
        }

        fprintf(temp, "%d|%s|%s|%s|%s|%.2f|%d|%d\n",
                b.id, b.name, b.source, b.destination,
                b.time, b.fare, b.totalSeats, b.availableSeats);
    }

    fclose(fp);
    fclose(temp);

    if (!found)
    {
        remove("data/buses_temp.txt");
        return 0;
    }

    if (remove(BUS_FILE) != 0)
    {
        remove("data/buses_temp.txt");
        return 0;
    }

    if (rename("data/buses_temp.txt", BUS_FILE) != 0)
    {
        printf("Error updating bus records.\n");
        return 0;
    }

    return 1;
}

float getBusFare(int busId)
{
    Bus b;
    FILE *fp = fopen(BUS_FILE, "r");

    if (fp == NULL)
        return -1;

    while (fscanf(fp,
           "%d|%49[^|]|%49[^|]|%49[^|]|%9[^|]|%f|%d|%d\n",
           &b.id, b.name, b.source, b.destination,
           b.time, &b.fare, &b.totalSeats,
           &b.availableSeats) == 8)
    {
        if (b.id == busId)
        {
            fclose(fp);
            return b.fare;
        }
    }

    fclose(fp);
    return -1;
}
