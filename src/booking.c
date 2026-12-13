
#include <stdio.h>
#include "booking.h"

void bookTicket(void)
{
    printf("Ticket booking coming soon.\n");
}

void cancelTicket(void)
{
    printf("Ticket cancellation coming soon.\n");
}

void viewBookings(void)
{
    printf("Booking details coming soon.\n");
}

#include <stdio.h>
#include <string.h>
#include "booking.h"
#include "user.h"
#include "bus.h"
#include "railway.h"

#define BOOKING_FILE "data/bookings.txt"
#define TEMP_FILE "data/bookings_temp.txt"

typedef struct
{
    int bookingId;
    int userId;
    char type;
    int transportId;
    int seats;
    float totalFare;
} Booking;

void bookTicket(void)
{
    Booking b;
    int choice;

    b.userId = getCurrentUserId();

    if (b.userId == 0)
    {
        printf("Please login before booking.\n");
        return;
    }

    printf("\n1. Book Bus Ticket\n");
    printf("2. Book Train Ticket\n");
    printf("Enter choice: ");

    if (scanf("%d", &choice) != 1)
        return;

    if (choice == 1)
        b.type = 'B';
    else if (choice == 2)
        b.type = 'T';
    else
    {
        printf("Invalid choice.\n");
        return;
    }

    printf("Enter Bus/Train ID: ");
    if (scanf("%d", &b.transportId) != 1)
        return;

    printf("Enter number of seats: ");
    if (scanf("%d", &b.seats) != 1 || b.seats <= 0)
    {
        printf("Invalid seat count.\n");
        return;
    }

    float fare;

    if (b.type == 'B')
    {
        fare = getBusFare(b.transportId);

        if (fare < 0 || !checkBusSeats(b.transportId, b.seats))
        {
            printf("Bus not found or insufficient seats.\n");
            return;
        }
    }
    else
    {
        fare = getTrainFare(b.transportId);

        if (fare < 0 || !checkTrainSeats(b.transportId, b.seats))
        {
            printf("Train not found or insufficient seats.\n");
            return;
        }
    }

    b.totalFare = fare * b.seats;

    FILE *fp = fopen(BOOKING_FILE, "a+");

    if (fp == NULL)
    {
        printf("Unable to open booking file.\n");
        return;
    }

    int maxId = 0;
    Booking old;

    while (fscanf(fp, "%d|%d|%c|%d|%d|%f\n",
        &old.bookingId, &old.userId, &old.type,
        &old.transportId, &old.seats, &old.totalFare) == 6)
    {
        if (old.bookingId > maxId)
            maxId = old.bookingId;
    }

    b.bookingId = maxId + 1;
    fclose(fp);

    int updated;

    if (b.type == 'B')
        updated = updateBusSeats(b.transportId, b.seats);
    else
        updated = updateTrainSeats(b.transportId, b.seats);

    if (!updated)
    {
        printf("Unable to update available seats.\n");
        return;
    }

    fp = fopen(BOOKING_FILE, "a");

    if (fp == NULL)
    {
        printf("Booking could not be saved.\n");
        if (b.type == 'B')
            updateBusSeats(b.transportId, -b.seats);
        else
            updateTrainSeats(b.transportId, -b.seats);
        return;
    }

    fprintf(fp, "%d|%d|%c|%d|%d|%.2f\n",
        b.bookingId, b.userId, b.type,
        b.transportId, b.seats, b.totalFare);

    fclose(fp);

    printf("\nTicket booked successfully!\n");
    printf("Booking ID: %d\n", b.bookingId);
    printf("Total Fare: %.2f\n", b.totalFare);
}

void viewBookings(void)
{
    int userId = getCurrentUserId();

    if (userId == 0)
    {
        printf("Please login first.\n");
        return;
    }

    Booking b;
    int found = 0;

    FILE *fp = fopen(BOOKING_FILE, "r");

    if (fp == NULL)
    {
        printf("No bookings available.\n");
        return;
    }

    printf("\n========== MY BOOKINGS ==========\n");

    while (fscanf(fp, "%d|%d|%c|%d|%d|%f\n",
        &b.bookingId, &b.userId, &b.type,
        &b.transportId, &b.seats, &b.totalFare) == 6)
    {
        if (b.userId == userId)
        {
            printf("\nBooking ID: %d\n", b.bookingId);
            printf("Type: %s\n",
                b.type == 'B' ? "Bus" : "Train");
            printf("Transport ID: %d\n", b.transportId);
            printf("Seats: %d\n", b.seats);
            printf("Total Fare: %.2f\n", b.totalFare);
            found = 1;
        }
    }

    if (!found)
        printf("You have no bookings.\n");

    fclose(fp);
}

void cancelTicket(void)
{
    int userId = getCurrentUserId();
    int cancelId, found = 0;
    Booking b, cancelled;

    if (userId == 0)
    {
        printf("Please login first.\n");
        return;
    }

    printf("Enter Booking ID to cancel: ");

    if (scanf("%d", &cancelId) != 1)
        return;

    FILE *fp = fopen(BOOKING_FILE, "r");
    FILE *temp = fopen(TEMP_FILE, "w");

    if (fp == NULL || temp == NULL)
    {
        if (fp) fclose(fp);
        if (temp) fclose(temp);

        printf("Unable to process cancellation.\n");
        return;
    }

    while (fscanf(fp, "%d|%d|%c|%d|%d|%f\n",
        &b.bookingId, &b.userId, &b.type,
        &b.transportId, &b.seats, &b.totalFare) == 6)
    {
        if (b.bookingId == cancelId && b.userId == userId)
        {
            cancelled = b;
            found = 1;
            continue;
        }

        fprintf(temp, "%d|%d|%c|%d|%d|%.2f\n",
            b.bookingId, b.userId, b.type,
            b.transportId, b.seats, b.totalFare);
    }

    fclose(fp);
    fclose(temp);

    if (!found)
    {
        remove(TEMP_FILE);
        printf("Booking not found.\n");
        return;
    }

    if (remove(BOOKING_FILE) != 0 ||
        rename(TEMP_FILE, BOOKING_FILE) != 0)
    {
        printf("Could not update booking records.\n");
        return;
    }

    int restored;

    if (cancelled.type == 'B')
        restored = updateBusSeats(
            cancelled.transportId, -cancelled.seats);
    else
        restored = updateTrainSeats(
            cancelled.transportId, -cancelled.seats);

    if (!restored)
    {
        printf("Booking was removed, but seats could not be restored. "
               "Please check the records.\n");
        return;
    }

    printf("Ticket cancelled successfully!\n");
}
