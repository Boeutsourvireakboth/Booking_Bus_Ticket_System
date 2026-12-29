#include "Bus.h"
using namespace std;

Bus::Bus() {
    busID = 0;
    busName = "";
    route = "";
    departureTime = "";
    totalSeats = 0;
    bookedSeats = 0;
    price = 0;
}

int Bus::availableSeats() {
    return totalSeats - bookedSeats;
}

void Bus::display() {
    cout << left
         << setw(5) << busID
         << setw(16) << busName
         << setw(22) << route
         << setw(14) << departureTime
         << setw(10) << availableSeats()
         << "$" << fixed << setprecision(2) << price
         << endl;
}
