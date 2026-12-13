
#include <stdio.h>
#include "common.h"
#include "bus.h"
#include "railway.h"
#include "user.h"
#include "booking.h"

int main(void)
{
    int choice;

    do
    {
        printf("\n====================================\n");
        printf(" BUS AND RAILWAY RESERVATION SYSTEM\n");
        printf("====================================\n");

        printf("1. Register User\n");
        printf("2. Login User\n");
        printf("3. View Buses\n");
        printf("4. Search Bus\n");
        printf("5. View Trains\n");
        printf("6. Search Train\n");
        printf("7. Book Ticket\n");
        printf("8. Cancel Ticket\n");
        printf("9. View Bookings\n");
        printf("10. View User Details\n");
        printf("0. Exit\n");

        printf("\nEnter your choice: ");

        if (scanf("%d", &choice) != 1)
        {
            printf("Invalid input! Please enter a number.\n");

            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF)
            {
            }

            continue;
        }

        switch (choice)
        {
            case 1:
                registerUser();
                break;

            case 2:
                if (loginUser())
                    printf("Login successful!\n");
                else
                    printf("Login failed!\n");
                break;

            case 3:
                displayBuses();
                break;

            case 4:
                searchBus();
                break;

            case 5:
                displayTrains();
                break;

            case 6:
                searchTrain();
                break;

            case 7:
                bookTicket();
                break;

            case 8:
                cancelTicket();
                break;

            case 9:
                viewBookings();
                break;

            case 10:
                displayUserDetails();
                break;

            case 0:
                printf("Thank you for using our system!\n");
                break;

            default:
                printf("Invalid choice! Try again.\n");
        }

    } while (choice != 0);

    return 0;
}
