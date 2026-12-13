
#ifndef BUS_H
#define BUS_H

void addBus(void);
void displayBuses(void);
void searchBus(void);

int checkBusSeats(int busId, int seats);
int updateBusSeats(int busId, int seats);

#endif

#ifndef BUS_H
#define BUS_H

void addBus(void);
void displayBuses(void);
void searchBus(void);

int checkBusSeats(int busId, int seats);
int updateBusSeats(int busId, int seats);
float getBusFare(int busId);

#endif
