
#include <stdio.h>
#include "railway.h"

void addTrain(void)
{
    printf("Add Train module coming soon.\n");
}

void displayTrains(void)
{
    printf("Train list module coming soon.\n");
}

void searchTrain(void)
{
    printf("Train search module coming soon.\n");
}

int checkTrainSeats(int trainId, int seats)
{
    return 0;
}

int updateTrainSeats(int trainId, int seats)
{
    return 0;
}

#include <stdio.h>
#include <string.h>
#include "railway.h"

#define TRAIN_FILE "data/trains.txt"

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
} Train;

void addTrain(void)
{
    Train t;
    FILE *fp = fopen(TRAIN_FILE, "a");

    if (fp == NULL)
    {
        printf("Unable to open train file.\n");
        return;
    }

    printf("\nEnter Train ID: ");
    scanf("%d", &t.id);

    printf("Enter Train Name (no spaces): ");
    scanf("%49s", t.name);

    printf("Enter Source (no spaces): ");
    scanf("%49s", t.source);

    printf("Enter Destination (no spaces): ");
    scanf("%49s", t.destination);

    printf("Enter Departure Time (HH:MM): ");
    scanf("%9s", t.time);

    printf("Enter Ticket Fare: ");
    scanf("%f", &t.fare);

    printf("Enter Total Seats: ");
    scanf("%d", &t.totalSeats);

    if (t.id <= 0 || t.fare < 0 || t.totalSeats <= 0)
    {
        printf("Invalid train details.\n");
        fclose(fp);
        return;
    }

    t.availableSeats = t.totalSeats;

    fprintf(fp, "%d|%s|%s|%s|%s|%.2f|%d|%d\n",
            t.id, t.name, t.source, t.destination,
            t.time, t.fare, t.totalSeats, t.availableSeats);

    fclose(fp);

    printf("Train added successfully!\n");
}

void displayTrains(void)
{
    Train t;
    FILE *fp = fopen(TRAIN_FILE, "r");

    if (fp == NULL)
    {
        printf("No train records found.\n");
        return;
    }

    printf("\n========== AVAILABLE TRAINS ==========\n");

    while (fscanf(fp,
           "%d|%49[^|]|%49[^|]|%49[^|]|%9[^|]|%f|%d|%d\n",
           &t.id, t.name, t.source, t.destination,
           t.time, &t.fare, &t.totalSeats,
           &t.availableSeats) == 8)
    {
        printf("\nTrain ID: %d\n", t.id);
        printf("Name: %s\n", t.name);
        printf("Route: %s to %s\n", t.source, t.destination);
        printf("Departure: %s\n", t.time);
        printf("Fare: %.2f\n", t.fare);
        printf("Available Seats: %d\n", t.availableSeats);
    }

    fclose(fp);
}

void searchTrain(void)
{
    Train t;
    int id, found = 0;

    FILE *fp = fopen(TRAIN_FILE, "r");

    if (fp == NULL)
    {
        printf("No train records found.\n");
        return;
    }

    printf("Enter Train ID to search: ");
    scanf("%d", &id);

    while (fscanf(fp,
           "%d|%49[^|]|%49[^|]|%49[^|]|%9[^|]|%f|%d|%d\n",
           &t.id, t.name, t.source, t.destination,
           t.time, &t.fare, &t.totalSeats,
           &t.availableSeats) == 8)
    {
        if (t.id == id)
        {
            printf("\nTrain Found!\n");
            printf("Name: %s\n", t.name);
            printf("Route: %s to %s\n", t.source, t.destination);
            printf("Time: %s\n", t.time);
            printf("Fare: %.2f\n", t.fare);
            printf("Available Seats: %d\n", t.availableSeats);
            found = 1;
            break;
        }
    }

    if (!found)
        printf("Train not found.\n");

    fclose(fp);
}

int checkTrainSeats(int trainId, int seats)
{
    Train t;
    FILE *fp = fopen(TRAIN_FILE, "r");

    if (fp == NULL)
        return 0;

    while (fscanf(fp,
           "%d|%49[^|]|%49[^|]|%49[^|]|%9[^|]|%f|%d|%d\n",
           &t.id, t.name, t.source, t.destination,
           t.time, &t.fare, &t.totalSeats,
           &t.availableSeats) == 8)
    {
        if (t.id == trainId)
        {
            fclose(fp);
            return seats > 0 && t.availableSeats >= seats;
        }
    }

    fclose(fp);
    return 0;
}

/* Positive seats = reserve.
   Negative seats = restore after cancellation. */

int updateTrainSeats(int trainId, int seats)
{
    Train t;
    int found = 0;

    FILE *fp = fopen(TRAIN_FILE, "r");
    FILE *temp = fopen("data/trains_temp.txt", "w");

    if (fp == NULL || temp == NULL)
    {
        if (fp != NULL) fclose(fp);
        if (temp != NULL) fclose(temp);
        return 0;
    }

    while (fscanf(fp,
           "%d|%49[^|]|%49[^|]|%49[^|]|%9[^|]|%f|%d|%d\n",
           &t.id, t.name, t.source, t.destination,
           t.time, &t.fare, &t.totalSeats,
           &t.availableSeats) == 8)
    {
        if (t.id == trainId)
        {
            int updated = t.availableSeats - seats;

            if (updated < 0 || updated > t.totalSeats)
            {
                fclose(fp);
                fclose(temp);
                remove("data/trains_temp.txt");
                return 0;
            }

            t.availableSeats = updated;
            found = 1;
        }

        fprintf(temp, "%d|%s|%s|%s|%s|%.2f|%d|%d\n",
                t.id, t.name, t.source, t.destination,
                t.time, t.fare, t.totalSeats, t.availableSeats);
    }

    fclose(fp);
    fclose(temp);

    if (!found)
    {
        remove("data/trains_temp.txt");
        return 0;
    }

    if (remove(TRAIN_FILE) != 0 ||
        rename("data/trains_temp.txt", TRAIN_FILE) != 0)
    {
        printf("Error updating train records.\n");
        return 0;
    }

    return 1;
}
float getTrainFare(int trainId)
{
    int id, totalSeats, availableSeats;
    char name[50], source[50], destination[50], time[10];
    float fare;

    FILE *fp = fopen(TRAIN_FILE, "r");
    if (fp == NULL)
        return -1;

    while (fscanf(fp,
        "%d|%49[^|]|%49[^|]|%49[^|]|%9[^|]|%f|%d|%d\n",
        &id, name, source, destination, time,
        &fare, &totalSeats, &availableSeats) == 8)
    {
        if (id == trainId)
        {
            fclose(fp);
            return fare;
        }
    }

    fclose(fp);
    return -1;
}