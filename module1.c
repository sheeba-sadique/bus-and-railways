module 1
#include "reservation.h"

/* Display seat availability */
void displaySeats(char transportType[])
{
    Reservation r[MAX_PASSENGERS];

    int booked[MAX_SEATS] = {0};
    int count, i, seat;

    count = loadBookings(r);

    for(i = 0; i < count; i++)
    {
        if(r[i].status == 1 &&
           strcmp(r[i].transportType, transportType) == 0)
        {
            seat = r[i].seatNumber;

            if(seat >= 1 && seat <= MAX_SEATS)
            {
                booked[seat - 1] = 1;
            }
        }
    }

    printf("\n===== %s SEAT AVAILABILITY =====\n",
           transportType);

    for(i = 0; i < MAX_SEATS; i++)
    {
        printf("Seat %d : ", i + 1);

        if(booked[i] == 0)
            printf("Available\n");
        else
            printf("Booked\n");
    }
}

/* Check whether a seat is available */
int checkSeatAvailability(char transportType[],
                          int seatNumber)
{
    Reservation r[MAX_PASSENGERS];

    int count, i;

    if(seatNumber < 1 || seatNumber > MAX_SEATS)
        return 0;

    count = loadBookings(r);

    for(i = 0; i < count; i++)
    {
        if(r[i].status == 1 &&
           strcmp(r[i].transportType, transportType) == 0 &&
           r[i].seatNumber == seatNumber)
        {
            return 0;
        }
    }

    return 1;
}