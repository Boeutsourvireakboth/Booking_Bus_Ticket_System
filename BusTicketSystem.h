#pragma once
#include <iostream>
#include <string>
#include <fstream>
#include <iomanip>
#include <cstdlib>
#include "Bus.h"
#include "Booking.h"

const int MAX_BUSES = 50;
const int MAX_BOOKINGS = 1000;

class BusTicketSystem {
private:
    Bus buses[MAX_BUSES];
    Booking bookings[MAX_BOOKINGS];

    int busCount;
    int bookingCount;

    int nextBusID;
    int nextBookingID;

    std::string adminUsername;
    std::string adminPassword;

public:
    BusTicketSystem();

    bool adminLogin();
    void changePassword();

    void addBus();
    void displayAllBuses();
    int findBus(int id);
    void searchBus();

    int findAvailableSeat(int busID, int totalSeats);

    void bookTicket();
    void cancelBooking();
    void displayAllBookings();

    void saveBookingsToFile();

    void menu();
    void run();
};
