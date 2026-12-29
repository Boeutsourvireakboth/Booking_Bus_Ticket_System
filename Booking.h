#pragma once
#include <string>

class Booking {
public:
    int bookingID;
    int busID;
    std::string passengerName;
    int seatNumber;
    bool isActive;

    Booking();
};
