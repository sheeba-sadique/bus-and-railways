#include <stdio.h>
#include "../include/bus.h"
#include "../include/railway.h"
#include "../include/user.h"
#include "../include/booking.h"

int main()
{
    int choice;

    do
    {
        printf("\n====================================");
        printf("\n BUS AND RAILWAY RESERVATION SYSTEM");
        printf("\n====================================");

        printf("\n1. User Registration");
        printf("\n2. User Login");
        printf("\n3. Bus Reservation");
        printf("\n4. Railway Reservation");
        printf("\n5. View Bookings");
        printf("\n6. Cancel Ticket");
        printf("\n7. Admin Login");
        printf("\n8. Exit");

        printf("\n\nEnter your choice: ");
        scanf("%d", &choice);

        switch(choice)
        {
            case 1:
                registerUser();
                break;

            case 2:
                loginUser();
                break;

            case 3:
                searchBus();
                break;

            case 4:
                searchTrain();
                break;

            case 5:
                viewBookings();
                break;

            case 6:
                cancelTicket();
                break;

            case 7:
                printf("\nAdmin module will be added.");
                break;

            case 8:
                printf("\nThank you for using the system!");
                break;

            default:
                printf("\nInvalid choice!");
        }

    } while(choice != 8);

    return 0;
}