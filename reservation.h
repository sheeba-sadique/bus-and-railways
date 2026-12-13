
#ifndef RESERVATION_H
#define RESERVATION_H

#include <stdio.h>
#include <string.h>

#define MAX_SEATS 10
#define MAX_PASSENGERS 100

/* Reservation structure */
typedef struct
{
    int bookingID;
    char name[50];
    int age;
    char transportType[10];
    char source[30];
    char destination[30];
    int seatNumber;
    float fare;
    int status;

} Reservation;

/* Module 1: Seat Management */
void displaySeats(char transportType[]);
int checkSeatAvailability(char transportType[], int seatNumber);

/* Module 2: Ticket Booking */
void bookTicket(void);

/* Module 3: Cancellation and File Management */
int loadBookings(Reservation r[]);
int saveBooking(Reservation r);
void cancelTicket(void);

/* Module 4: Main Menu and Reports */
void displayMenu(void);
void displayReports(void);

#endif

