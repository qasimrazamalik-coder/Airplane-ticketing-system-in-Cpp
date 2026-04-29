# Architecture

The system is split into a small set of focused layers:

- `ConsoleUI` handles interactive input and menu flow.
- `AuthService`, `FlightService`, and `BookingService` own business rules.
- `PricingCalculator` and `PaymentEngine` are isolated domain modules.
- `JsonStore` handles JSON-lines persistence with lazy service loading.
- `Logger` writes timestamped events to an append-only log file.

The services use `std::shared_ptr` for shared infrastructure dependencies and STL containers for owned in-memory indexes. No raw owning pointers are used.

