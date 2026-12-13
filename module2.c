#include "reservation.h"

void bookTicket(void)
{
    Reservation r;
    Reservation records[MAX_PASSENGERS];

    int choice, count, i, maxID = 1000;

    printf("\n===== TICKET BOOKING =====\n");

    printf("\n1. Bus");
    printf("\n2. Railway");

    printf("\nEnter transport choice: ");

    if(scanf("%d", &choice) != 1)
    {
        printf("Invalid input!\n");
        return;
    }

    if(choice == 1)
    {
        strcpy(r.transportType, "Bus");
        r.fare = 200;
    }
    else if(choice == 2)
    {
        strcpy(r.transportType, "Train");
        r.fare = 350;
    }
    else
    {
        printf("Invalid transport choice!\n");
        return;
    }

    printf("\nEnter passenger name: ");
    scanf(" %49[^\n]", r.name);

    printf("Enter age: ");

    if(scanf("%d", &r.age) != 1 ||
       r.age < 1 || r.age > 120)
    {
        printf("Invalid age!\n");
        return;
    }

    printf("Enter source: ");
    scanf(" %29[^\n]", r.source);

    printf("Enter destination: ");
    scanf(" %29[^\n]", r.destination);

    displaySeats(r.transportType);

    printf("\nEnter seat number: ");

    if(scanf("%d", &r.seatNumber) != 1)
    {
        printf("Invalid seat number!\n");
        return;
    }

    if(!checkSeatAvailability(r.transportType,
                              r.seatNumber))
    {
        printf("Seat is unavailable or invalid!\n");
        return;
    }

    count = loadBookings(records);

    if(count >= MAX_PASSENGERS)
    {
        printf("Booking limit reached!\n");
        return;
    }

    for(i = 0; i < count; i++)
    {
        if(records[i].bookingID > maxID)
            maxID = records[i].bookingID;
    }

    r.bookingID = maxID + 1;
    r.status = 1;

    if(!saveBooking(r))
    {
        printf("Unable to save booking!\n");
        return;
    }

    printf("\n===== BOOKING SUCCESSFUL =====\n");

    printf("Booking ID : %d\n", r.bookingID);
    printf("Name       : %s\n", r.name);
    printf("Age        : %d\n", r.age);
    printf("Transport  : %s\n", r.transportType);
    printf("Source     : %s\n", r.source);
    printf("Destination: %s\n", r.destination);
    printf("Seat       : %d\n", r.seatNumber);
    printf("Fare       : Rs. %.2f\n", r.fare);
}
