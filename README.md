# Bus Ticket Booking System

A console-based bus ticket booking system written in C++. The program lets an administrator add buses, search routes, book and cancel tickets, view bookings, and export booking records as a text or CSV file.

## Requirements

- A C++ compiler with C++17 support
- `g++` (for the commands below). On Windows, install [MSYS2](https://www.msys2.org/) and its MinGW-w64 `g++` toolchain, or use another distribution that provides `g++`.

Check that `g++` is available in your terminal:

```sh
g++ --version
```

## Build and run

Run these commands from the repository folder.

### Windows (PowerShell)

```powershell
g++ -std=c++17 main.cpp BusTicketSystem.cpp Bus.cpp Booking.cpp -o bus_ticket.exe
.\bus_ticket.exe
```

### Linux or macOS

```sh
g++ -std=c++17 main.cpp BusTicketSystem.cpp Bus.cpp Booking.cpp -o bus_ticket
./bus_ticket
```

The first command compiles the source files into an executable. Run it again after changing the code to rebuild.

## Sign in

The default administrator credentials are:

- Username: `admin`
- Password: `123`

You can choose to change the password after signing in. The changed password is kept only while that program session is running.

## Try the program

After signing in, use the numbered menu. A quick booking flow is:

1. Choose **1. Add Bus Information** and enter a bus name, route, departure time, seat count, and ticket price.
2. Choose **2. Display All Buses** to see the assigned bus ID.
3. Choose **4. Book Ticket**, enter that bus ID, a ticket quantity, and the passenger name.
4. Choose **6. Display All Bookings** to review the booking IDs and seat numbers.
5. Choose **5. Cancel Booking** and enter a booking ID to cancel a ticket.
6. Choose **7. Save Bookings to File** and select text or CSV export.

Exports are written to `bookings.txt` or `bookings.csv` in the program's current working directory. Saving to a given format replaces that file if it already exists.

## Project files

- `main.cpp`: program entry point
- `BusTicketSystem.cpp` / `BusTicketSystem.h`: menus and booking system logic
- `Bus.cpp` / `Bus.h`: bus data and seat calculations
- `Booking.cpp` / `Booking.h`: booking data

## Notes

Bus and booking data are held in memory for the current run. Exporting creates a report, but the program does not load that report on a later run. Add buses and bookings again after restarting the program.

## Demo Test 
Psate this in the terminal : g++ -std=c++17 main.cpp BusTicketSystem.cpp Bus.cpp Booking.cpp -o bus_ticket.exe
.\bus_ticket.exe