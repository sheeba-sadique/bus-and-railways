#include "reservation.h"

/* Read all booking records */
int loadBookings(Reservation r[])
{
    FILE *fp;
    char line[256];
    int count = 0;

    fp = fopen("booking.txt", "r");

    if(fp == NULL)
        return 0;

    while(fgets(line, sizeof(line), fp) != NULL)
    {
        if(count >= MAX_PASSENGERS)
            break;

        if(sscanf(line,
           "%d|%49[^|]|%d|%9[^|]|%29[^|]|%29[^|]|%d|%f|%d",
           &r[count].bookingID,
           r[count].name,
           &r[count].age,
           r[count].transportType,
           r[count].source,
           r[count].destination,
           &r[count].seatNumber,
           &r[count].fare,
           &r[count].status) == 9)
        {
            count++;
        }
    }

    fclose(fp);

    return count;
}

/* Save a new booking */
int saveBooking(Reservation r)
{
    FILE *fp;

    fp = fopen("booking.txt", "a");

    if(fp == NULL)
    {
        printf("Error opening booking file!\n");
        return 0;
    }

    fprintf(fp, "%d|%s|%d|%s|%s|%s|%d|%.2f|%d\n",
        r.bookingID,
        r.name,
        r.age,
        r.transportType,
        r.source,
        r.destination,
        r.seatNumber,
        r.fare,
        r.status);

    fclose(fp);

    return 1;
}

/* Cancel an existing ticket */
void cancelTicket(void)
{
    Reservation r[MAX_PASSENGERS];

    FILE *fp;

    int count, id, i, found = 0;

    printf("\n===== TICKET CANCELLATION =====\n");

    printf("Enter booking ID: ");

    if(scanf("%d", &id) != 1)
    {
        printf("Invalid booking ID!\n");
        return;
    }

    count = loadBookings(r);

    for(i = 0; i < count; i++)
    {
        if(r[i].bookingID == id && r[i].status == 1)
        {
            r[i].status = 0;
            found = 1;
            break;
        }
    }

    if(!found)
    {
        printf("Booking not found or already cancelled!\n");
        return;
    }

    fp = fopen("booking.txt", "w");

    if(fp == NULL)
    {
        printf("Unable to update booking file!\n");
        return;
    }

    for(i = 0; i < count; i++)
    {
        fprintf(fp, "%d|%s|%d|%s|%s|%s|%d|%.2f|%d\n",
            r[i].bookingID,
            r[i].name,
            r[i].age,
            r[i].transportType,
            r[i].source,
            r[i].destination,
            r[i].seatNumber,
            r[i].fare,
            r[i].status);
    }

    fclose(fp);

    printf("\nTicket cancelled successfully!\n");
}

