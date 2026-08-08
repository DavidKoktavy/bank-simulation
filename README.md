# Bank Account Simulation (C++)

A small, well-documented C++ project that simulates basic banking operations —
deposits, withdrawals, transfers, and transaction history — built as a
learning resource for object-oriented programming (OOP) in C++.

## What it demonstrates

| Concept | Where to see it |
|---|---|
| Classes & encapsulation | `BankAccount` keeps its balance private and only exposes safe methods |
| Constructors & validation | `BankAccount::BankAccount(...)` rejects a negative starting balance |
| Exceptions for error handling | `deposit()` / `withdraw()` throw `std::invalid_argument` / `std::runtime_error` |
| Composition | `Bank` owns many `BankAccount` objects |
| Smart pointers (`std::unique_ptr`) | `Bank` manages account memory automatically, no manual `delete` |
| Containers (`std::unordered_map`, `std::vector`) | Fast account lookup, transaction history log |
| Separating declaration/definition | `.hpp` headers vs `.cpp` implementation files |
| `try` / `catch` in practice | `main.cpp` intentionally triggers and catches 3 different errors |

## Project structure

```
bank-simulation/
├── include/
│   ├── BankAccount.hpp   # BankAccount class declaration (the "interface")
│   └── Bank.hpp          # Bank class declaration
├── src/
│   ├── BankAccount.cpp   # BankAccount class implementation
│   ├── Bank.cpp          # Bank class implementation
│   └── main.cpp          # Demo program that ties everything together
├── Makefile              # One-command build
└── README.md
```

## How it works

- **`BankAccount`** represents one customer's account. It stores an
  account number, owner name, balance, and a log of every transaction.
  Deposits and withdrawals are validated (no negative or zero amounts,
  no overdrawing).
- **`Bank`** owns a collection of `BankAccount`s (keyed by account number)
  and coordinates operations that touch more than one account, like
  `transfer()`, which is really just "withdraw from one, deposit into
  the other," done safely so a failed withdrawal never loses money.
- **`main.cpp`** runs a short simulation: opens two accounts, deposits,
  withdraws, transfers between them, deliberately triggers a few errors
  to show exception handling, then prints a statement for each account.

## Building and running

You need a C++17-capable compiler (e.g. `g++` or `clang++`).

```bash
make        # builds the executable ./bank_simulation
make run    # builds and runs it in one step
make clean  # removes the built binary
```

Or compile manually without `make`:

```bash
g++ -std=c++17 -Wall -Wextra -Iinclude src/*.cpp -o bank_simulation
./bank_simulation
```

## Example output

```
Bank now has 2 accounts.

[Expected error caught] Insufficient funds for withdrawal.

[Expected error caught] No account found with number: ACC9999

[Expected error caught] Deposit amount must be positive.

==============================================
Statement for account: ACC1002 (David Koktavy)
----------------------------------------------
  - Deposited 1000.00 | New balance: 1000.00
  - Withdrew 200.00 | New balance: 800.00
  - Withdrew 300.00 | New balance: 500.00
----------------------------------------------
Current balance: 500.00
==============================================
```

## Ideas for extending this project

These are good next steps if you want to keep learning from this codebase:

- Add interest calculation (e.g. `applyMonthlyInterest(double rate)`)
- Add account types (`SavingsAccount`, `CheckingAccount`) using inheritance
- Persist accounts to a file or SQLite database so data survives a restart
- Add unit tests (e.g. with [Catch2](https://github.com/catchorg/Catch2) or GoogleTest)
- Wrap it in a simple command-line menu for interactive use
- Add multi-threading and a mutex around each account to simulate concurrent transactions safely

## License

Feel free to use this project for learning purposes. Consider adding an
open-source license (e.g. MIT) if you plan to publish it publicly.
