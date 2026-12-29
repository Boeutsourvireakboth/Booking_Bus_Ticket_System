#pragma once
#include <iostream>
#include <string>
#include <iomanip>

class Bus {
public:
    int busID;
    std::string busName;
    std::string route;
    std::string departureTime;
    int totalSeats;
    int bookedSeats;
    double price;

    Bus();

    int availableSeats();
    void display();
};
