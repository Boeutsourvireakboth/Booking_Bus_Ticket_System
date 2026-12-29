#include "BusTicketSystem.h"
#include <algorithm>
using namespace std;

BusTicketSystem::BusTicketSystem() {
    busCount = 0;
    bookingCount = 0;
    nextBusID = 1;
    nextBookingID = 1;
    adminUsername = "admin";
    adminPassword = "123";
}

bool BusTicketSystem::adminLogin() {
    string username, password;
    cout << "\n========== ADMIN LOGIN ==========\n";
    cout << "Enter Username: ";
    cin >> username;
    cout << "Enter Password: ";
    cin >> password;

    // Convert both input and stored values to lowercase
    string inputUser = username;
    string inputPass = password;
    transform(inputUser.begin(), inputUser.end(), inputUser.begin(), ::tolower);
    transform(inputPass.begin(), inputPass.end(), inputPass.begin(), ::tolower);

    string storedUser = adminUsername;
    string storedPass = adminPassword;
    transform(storedUser.begin(), storedUser.end(), storedUser.begin(), ::tolower);
    transform(storedPass.begin(), storedPass.end(), storedPass.begin(), ::tolower);

    if (inputUser == storedUser && inputPass == storedPass) {
        cout << "\nLogin successful!\nWelcome Admin!\n";
        return true;
    } else {
        cout << "\nInvalid username or password!\n";
        return false;
    }
}

void BusTicketSystem::changePassword() {
    string newPassword;
    cout << "\n========== CHANGE PASSWORD ==========\n";
    cout << "Enter New Password: ";
    cin >> newPassword;

    // Store password in lowercase for consistency
    transform(newPassword.begin(), newPassword.end(), newPassword.begin(), ::tolower);
    adminPassword = newPassword;

    cout << "\nPassword changed successfully!\n";
}


void BusTicketSystem::addBus() {
    if (busCount >= MAX_BUSES) {
        cout << "\nBus list is full!\n";
        return;
    }
    Bus b;
    b.busID = nextBusID;
    cin.ignore();
    cout << "\n========== ADD BUS ==========\n";
    cout << "Enter Bus Name: ";
    getline(cin, b.busName);
    cout << "Enter Route: ";
    getline(cin, b.route);
    cout << "Enter Departure Time: ";
    getline(cin, b.departureTime);
    cout << "Enter Total Seats: ";
    cin >> b.totalSeats;
    cout << "Enter Ticket Price: $";
    cin >> b.price;
    b.bookedSeats = 0;

    buses[busCount] = b;
    busCount++;
    nextBusID++;
    cout << "\nBus added successfully!\nBus ID: " << b.busID << endl;
}

void BusTicketSystem::displayAllBuses() {
    if (busCount == 0) {
        cout << "\nNo buses available.\n";
        return;
    }
    cout << "\n================ ALL BUSES ================\n";
    cout << left << setw(5) << "ID"
         << setw(16) << "Name"
         << setw(22) << "Route"
         << setw(14) << "Time"
         << setw(10) << "Seats"
         << "Price" << endl;
    cout << "==============================================================\n";
    for (int i = 0; i < busCount; i++) {
        buses[i].display();
    }
    cout << "==============================================================\n";
}

int BusTicketSystem::findBus(int id) {
    for (int i = 0; i < busCount; i++) {
        if (buses[i].busID == id) return i;
    }
    return -1;
}

void BusTicketSystem::searchBus() {
    if (busCount == 0) {
        cout << "\nNo buses available.\n";
        return;
    }
    int choice;
    cout << "\n========== SEARCH BUS ==========\n";
    cout << "1. Search by Bus ID\n2. Search by Route\nChoose: ";
    cin >> choice;

    if (choice == 1) {
        int id;
        cout << "Enter Bus ID: ";
        cin >> id;
        int index = findBus(id);
        if (index == -1) cout << "\nBus not found.\n";
        else {
            cout << "\nBus Found:\n";
            cout << left << setw(5) << "ID"
                 << setw(16) << "Name"
                 << setw(22) << "Route"
                 << setw(14) << "Time"
                 << setw(10) << "Seats"
                 << "Price" << endl;
            buses[index].display();
        }
    } else if (choice == 2) {
        string route;
        cin.ignore();
        cout << "Enter Route: ";
        getline(cin, route);
        bool found = false;
        for (int i = 0; i < busCount; i++) {
            if (buses[i].route.find(route) != string::npos) {
                buses[i].display();
                found = true;
            }
        }
        if (!found) cout << "\nNo bus found.\n";
    } else {
        cout << "\nInvalid choice.\n";
    }
}

int BusTicketSystem::findAvailableSeat(int busID, int totalSeats) {
    for (int seat = 1; seat <= totalSeats; seat++) {
        bool taken = false;
        for (int i = 0; i < bookingCount; i++) {
            if (bookings[i].busID == busID &&
                bookings[i].isActive &&
                bookings[i].seatNumber == seat) {
                taken = true;
                break;
            }
        }
        if (!taken) return seat;
    }
    return -1;
}

void BusTicketSystem::bookTicket() {
    if (busCount == 0) {
        cout << "\nNo buses available.\n";
        return;
    }
    int id;
    cout << "\nEnter Bus ID: ";
    cin >> id;
    int index = findBus(id);
    if (index == -1) {
        cout << "\nBus not found.\n";
        return;
    }
    if (buses[index].availableSeats() == 0) {
        cout << "\nSorry, this bus is fully booked!\n";
        return;
    }
    int quantity;
    cout << "Available Seats: " << buses[index].availableSeats() << endl;
    cout << "How many tickets do you want? ";
    cin >> quantity;
    if (quantity <= 0) {
        cout << "\nInvalid quantity.\n";
        return;
    }
    if (quantity > buses[index].availableSeats()) {
        cout << "\nNot enough seats available.\n";
        return;
    }
    if (bookingCount + quantity > MAX_BOOKINGS) {
        cout << "\nBooking list is full.\n";
        return;
    }

    string name;
    cin.ignore();
    cout << "Enter Passenger Name: ";
    getline(cin, name);

    int firstBookingID = nextBookingID;
    int assignedSeats[MAX_BOOKINGS];
    int assignedCount = 0;

    for (int i = 0; i < quantity; i++) {
        Booking b;
        b.bookingID = nextBookingID;
        b.busID = id;
        b.passengerName = name;
        b.seatNumber = findAvailableSeat(id, buses[index].totalSeats);
        b.isActive = true;

        bookings[bookingCount] = b;
        assignedSeats[assignedCount++] = b.seatNumber;

        bookingCount++;
        nextBookingID++;
        buses[index].bookedSeats++;
    }

    double totalPrice = buses[index].price * quantity;

    cout << "\n====================================\n";
    cout << "     TICKET BOOKED SUCCESSFULLY\n";
    cout << "====================================\n";
    cout << "Bus Name     : " << buses[index].busName << endl;
    cout << "Route        : " << buses[index].route << endl;
    cout << "Passenger    : " << name << endl;
    cout << "Tickets      : " << quantity << endl;
    cout << "Booking ID   : " << firstBookingID << " - "
         << firstBookingID + quantity - 1 << endl;
    cout << "Seat Number(s): ";
    for (int i = 0; i < assignedCount; i++) {
        cout << assignedSeats[i];
        if (i != assignedCount - 1) cout << ", ";
    }
    cout << endl;
    cout << "Total Price  : $" << fixed << setprecision(2) << totalPrice << endl;
    cout << "====================================\n";
}

void BusTicketSystem::cancelBooking() {
    if (bookingCount == 0) {
        cout << "\nNo bookings available.\n";
        return;
    }
    int id;
    cout << "\nEnter Booking ID to cancel: ";
    cin >> id;

    for (int i = 0; i < bookingCount; i++) {
        if (bookings[i].bookingID == id && bookings[i].isActive) {
            bookings[i].isActive = false;
            int index = findBus(bookings[i].busID);
            if (index != -1) buses[index].bookedSeats--;
            cout << "\nBooking cancelled successfully!\n";
            return;
        }
    }
    cout << "\nBooking not found or already cancelled.\n";
}

void BusTicketSystem::displayAllBookings() {
    if (bookingCount == 0) {
        cout << "\nNo bookings available.\n";
        return;
    }
    cout << "\n================ ALL BOOKINGS ================\n";
    cout << left << setw(12) << "Booking ID"
         << setw(8) << "Bus ID"
         << setw(20) << "Passenger"
         << setw(8) << "Seat"
         << "Status" << endl;
    cout << "==============================================================\n";
    for (int i = 0; i < bookingCount; i++) {
        cout << left << setw(12) << bookings[i].bookingID
             << setw(8) << bookings[i].busID
             << setw(20) << bookings[i].passengerName
             << setw(8) << bookings[i].seatNumber
             << (bookings[i].isActive ? "Active" : "Cancelled") << endl;
    }
    cout << "==============================================================\n";
}

void BusTicketSystem::saveBookingsToFile() {
    if (bookingCount == 0) {
        cout << "\nNo bookings available.\n";
        return;
    }
    int choice;
    cout << "\n========== SAVE BOOKINGS ==========\n";
    cout << "1. Save as Text File\n2. Save as CSV File\nChoose: ";
    cin >> choice;

    string filename;
    if (choice == 1) filename = "bookings.txt";
    else if (choice == 2) filename = "bookings.csv";
    else {
        cout << "\nInvalid choice.\n";
        return;
    }

    ofstream file(filename);
    if (!file) {
        cout << "\nError opening file.\n";
        return;
    }

    if (choice == 2) {
        file << "BookingID,BusID,PassengerName,SeatNumber,Status\n";
        for (int i = 0; i < bookingCount; i++) {
            file << bookings[i].bookingID << ","
                 << bookings[i].busID << ","
                 << bookings[i].passengerName << ","
                 << bookings[i].seatNumber << ","
                 << (bookings[i].isActive ? "Active" : "Cancelled") << endl;
        }
    } else {
        file << "========== BOOKING RECORDS ==========\n";
        for (int i = 0; i < bookingCount; i++) {
            file << "Booking ID : " << bookings[i].bookingID << endl;
            file << "Bus ID     : " << bookings[i].busID << endl;
            file << "Passenger  : " << bookings[i].passengerName << endl;
            file << "Seat Number: " << bookings[i].seatNumber << endl;
            file << "Status     : " << (bookings[i].isActive ? "Active" : "Cancelled") << endl;
            file << "-------------------------------------\n";
        }
    }
    file.close();
    cout << "\nBookings saved successfully!\nFile name: " << filename << endl;
}

void BusTicketSystem::menu() {
    int choice;
    do {
        cout << "\n==============================================\n";
        cout << "       BUS TICKET BOOKING SYSTEM\n";
        cout << "==============================================\n";
        cout << "1. Add Bus Information\n";
        cout << "2. Display All Buses\n";
        cout << "3. Search Bus\n";
        cout << "4. Book Ticket\n";
        cout << "5. Cancel Booking\n";
        cout << "6. Display All Bookings\n";
        cout << "7. Save Bookings to File\n";
        cout << "8. Exit\n";
        cout << "==============================================\n";
        cout << "Choose: ";
        cin >> choice;

        switch (choice) {
            case 1: addBus(); break;
            case 2: displayAllBuses(); break;
            case 3: searchBus(); break;
            case 4: bookTicket(); break;
            case 5: cancelBooking(); break;
            case 6: displayAllBookings(); break;
            case 7: saveBookingsToFile(); break;
            case 8: cout << "\nThank you for using the system!\n"; exit(0);
            default: cout << "\nInvalid choice. Please try again.\n";
        }
    } while (true);
}

void BusTicketSystem::run() {
    bool login = false;
    while (!login) {
        login = adminLogin();
        if (!login) {
            string answer;
            cout << "\nTry again? (Yes/No): ";
            cin >> answer;
            // Accept multiple variations of "No"
            if (answer == "No" || answer == "no" || answer == "N" || answer == "n") {
                cout << "\nProgram closed.\n";
                return;
            }
        }
    }

    string changeAnswer;
    cout << "\nDo you want to change your password? (Yes/No): ";
    cin >> changeAnswer;
    if (changeAnswer == "Yes" || changeAnswer == "yes") changePassword();

    menu();
}

