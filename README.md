# Airplane Ticketing System in C++

A modular, C++17 console application for airline ticket search, booking, cancellation, modification, pricing, mock payments, and admin flight management.

## Features

- User registration and login with salted password hashes
- Admin flight management: add, remove, list, and report flights
- User workflows: search flights, book tickets, cancel tickets, modify bookings, view history
- Seat availability controls with sold-out protection
- Dynamic pricing with cabin class, demand multiplier, service fee, and tax
- Mock payment engine with receipt IDs
- JSON-lines persistence for users, flights, and bookings
- Lazy service loading to keep startup and memory use small
- Timestamped file logging
- Google Test unit coverage for auth, booking, flight search, and pricing

## Project Structure

```text
AirplaneTicketingSystemCpp/
  CMakeLists.txt
  README.md
  data/
    flights.jsonl
    users.jsonl
    bookings.jsonl
  docs/
    ARCHITECTURE.md
  include/ats/
    AuthService.h
    Booking.h
    BookingService.h
    ConsoleUI.h
    Exceptions.h
    Flight.h
    FlightService.h
    JsonStore.h
    Logger.h
    PasswordHasher.h
    Payment.h
    PricingCalculator.h
    Types.h
    User.h
  src/
    AuthService.cpp
    BookingService.cpp
    ConsoleUI.cpp
    FlightService.cpp
    JsonStore.cpp
    Logger.cpp
    PasswordHasher.cpp
    Payment.cpp
    PricingCalculator.cpp
    Types.cpp
    main.cpp
  tests/
    AuthTests.cpp
    BookingTests.cpp
    FlightSearchTests.cpp
    PricingTests.cpp
    TestSupport.h
```

## Requirements

- CMake 3.20+
- C++17 compiler
- Internet access on first test configure so CMake can fetch Google Test

On Windows with WinLibs/MinGW:

```powershell
g++ --version
cmake --version
```

## Build

```powershell
cd "D:\AirplaneTicketingSystemCpp"
cmake -S . -B build -G "Ninja"
cmake --build build
```

If Ninja is not available, use CMake's default generator:

```powershell
cmake -S . -B build
cmake --build build
```

## Run

From the project root:

```powershell
.\build\airplane_ticketing_system.exe
```

The application automatically creates a default admin account on first run:

```text
username: admin
password: admin123
```

Sample flights are included in `data/flights.jsonl`.

## Usage Examples

Admin flow:

```text
1. Login
Username: admin
Password: admin123
Admin -> Add flight / List flights / Remove flight / Reports
```

Customer flow:

```text
2. Register
Username: alice
Password: secret1
User -> Search flights -> Book ticket -> View history
```

Search supports `*` for origin, destination, or date when you want a wildcard.

## Test

```powershell
cd "D:\AirplaneTicketingSystemCpp"
cmake -S . -B build -G "Ninja" -DBUILD_TESTING=ON
cmake --build build
ctest --test-dir build --output-on-failure
```

## Data Format

Data is stored as JSON-lines:

- `data/users.jsonl`
- `data/flights.jsonl`
- `data/bookings.jsonl`

Each line is one JSON object, which keeps reads simple and allows large files to be processed incrementally later.

## Notes

This project is intentionally dependency-light. Passwords are salted and hashed before storage, payment is simulated locally, and all external I/O is limited to local files and logs.

