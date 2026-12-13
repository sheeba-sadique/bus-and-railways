#include "reservation.h"

/* Display main menu */
void displayMenu(void)
{
    printf("\n=======================================\n");
    printf(" BUS AND RAILWAY RESERVATION SYSTEM\n");
    printf("=======================================\n");

    printf("\n1. Display Bus Seats");
    printf("\n2. Display Railway Seats");
    printf("\n3. Book Ticket");
    printf("\n4. Cancel Ticket");
    printf("\n5. View Reservation Reports");
    printf("\n6. Exit");

    printf("\n\nEnter your choice: ");
}

/* Display reservation reports */
void displayReports(void)
{
    Reservation r[MAX_PASSENGERS];

    int count, i;
    int active = 0, cancelled = 0;

    float revenue = 0;

    count = loadBookings(r);

    printf("\n===== RESERVATION REPORT =====\n");

    if(count == 0)
    {
        printf("No reservation records found!\n");
        return;
    }

    for(i = 0; i < count; i++)
    {
        printf("\nBooking ID : %d", r[i].bookingID);
        printf("\nPassenger  : %s", r[i].name);
        printf("\nTransport  : %s", r[i].transportType);
        printf("\nSource     : %s", r[i].source);
        printf("\nDestination: %s", r[i].destination);
        printf("\nSeat Number: %d", r[i].seatNumber);
        printf("\nFare       : Rs. %.2f", r[i].fare);

        if(r[i].status == 1)
        {
            printf("\nStatus     : Active");
            active++;
            revenue += r[i].fare;
        }
        else
        {
            printf("\nStatus     : Cancelled");
            cancelled++;
        }

        printf("\n------------------------------\n");
    }

    printf("\n===== BOOKING SUMMARY =====\n");

    printf("Total Records      : %d\n", count);
    printf("Active Bookings    : %d\n", active);
    printf("Cancelled Bookings : %d\n", cancelled);
    printf("Active Fare Total  : Rs. %.2f\n", revenue);
}

/* Main function */
int main(void)
{
    int choice;

    do
    {
        displayMenu();

        if(scanf("%d", &choice) != 1)
        {
            printf("\nInvalid input!\n");
            return 1;
        }

        switch(choice)
        {
            case 1:
                displaySeats("Bus");
                break;

            case 2:
                displaySeats("Train");
                break;

            case 3:
                bookTicket();
                break;

            case 4:
                cancelTicket();
                break;

            case 5:
                displayReports();
                break;

            case 6:
                printf("\nThank you for using our system!\n");
                break;

            default:
                printf("\nInvalid choice! Please try again.\n");
        }

    } while(choice != 6);

    return 0;
}

