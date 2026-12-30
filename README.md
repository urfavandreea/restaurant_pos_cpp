# RestaurantPOS

A C++17 console-based Point of Sale (POS) application for managing restaurant tables, orders, and asynchronous ticket/receipt printing to text files.

## Features

- **Menu management:** Loads products (`starter`, `main`, `dessert`, `drink`) from `menu.csv`, supporting availability flags and integer pricing (in bani) to avoid floating-point errors.
- **Table & order lifecycle:** Open tables, add items with quantities and optional notes, inspect running totals, send orders, print receipts (`cash` / `card`), and close tables.
- **Asynchronous printing:** Uses a dedicated `Printer` component to route formatted tickets to `kitchen/`, `bar/`, and `receipts/` folders without blocking the console loop. Pending jobs are flushed cleanly on `exit`.
- **Input validation:** Safely handles unknown commands, missing/invalid arguments, unavailable products, empty orders, and invalid table states.

## Architecture & Class Diagram

The project follows object-oriented design principles with a clean separation between domain models, command handling, and output formatting:

- **Domain:** `Product`, `MenuCatalog`, `OrderItem`, `Order`, `Table`, `TableManager`
- **Formatting (Strategy/Polymorphism):** `IDocumentFormatter` interface implemented by `KitchenFormatter`, `BarFormatter`, and `ReceiptFormatter`
- **I/O & Control:** `Printer` (asynchronous file output) and `CommandProcessor` (CLI parsing and validation)

![Class Diagram](RestaurantPOS-classes.png)

## Project Structure

```text
RestaurantPOS/
├── src/                      # C++17 headers and source files
├── tests/                    # Automated test runner, scenario_basic.txt, test_menu.csv
├── menu.csv                  # Default menu loaded at startup
├── CMakeLists.txt            # CMake build and CTest configuration
└── RestaurantPOS-classes.png # UML class diagram
```

## Build & Run (Windows / MinGW)

```powershell
cmake -S . -B build-mingw -G "MinGW Makefiles"
cmake --build build-mingw
.\build-mingw\pos.exe
```

## Automated Testing (CTest)

```powershell
ctest --test-dir build-mingw -V
```

## Available Commands

| Command | Description |
| :--- | :--- |
| `list-menu` | List all menu items grouped by category |
| `list-tables` | Show currently active tables |
| `open-table <table-id>` | Open a table |
| `add-item <table-id> <product-id> <qty> [note]` | Add a product to a table's order |
| `show-table <table-id>` | Display current items and total |
| `send-order <table-id>` | Send order tickets to kitchen/bar |
| `print-receipt <table-id> <cash\|card>` | Print the receipt |
| `close-table <table-id>` | Close an active table |
| `exit` | Wait for pending print jobs and quit |