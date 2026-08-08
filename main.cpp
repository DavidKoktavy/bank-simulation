#include "Bank.hpp"
#include <iostream>

/**
 * This file simulates a small day at the bank:
 *   1. Two customers open accounts.
 *   2. Money is deposited.
 *   3. One customer withdraws money.
 *   4. A transfer is made between the two accounts.
 *   5. We try a few invalid operations on purpose, to show
 *      how errors are handled with try/catch.
 *   6. We print final statements for everyone.
 */
int main() {
    Bank bank;

    // ---- 1. Open accounts ----
    bank.openAccount("ACC1001", "Alice Novak", 500.0);
    bank.openAccount("ACC1002", "David Koktavy", 1000.0);

    std::cout << "Bank now has " << bank.accountCount() << " accounts.\n\n";

    // ---- 2. Deposits ----
    bank.getAccount("ACC1001").deposit(150.50);

    // ---- 3. Withdrawal ----
    bank.getAccount("ACC1002").withdraw(200.0);

    // ---- 4. Transfer between accounts ----
    bank.transfer("ACC1002", "ACC1001", 300.0);

    // ---- 5. Handling errors gracefully ----
    try {
        bank.getAccount("ACC1001").withdraw(999999.0); // way more than the balance
    } catch (const std::runtime_error& e) {
        std::cout << "[Expected error caught] " << e.what() << "\n\n";
    }

    try {
        bank.getAccount("ACC9999"); // account that does not exist
    } catch (const std::out_of_range& e) {
        std::cout << "[Expected error caught] " << e.what() << "\n\n";
    }

    try {
        bank.getAccount("ACC1001").deposit(-50.0); // negative deposit
    } catch (const std::invalid_argument& e) {
        std::cout << "[Expected error caught] " << e.what() << "\n\n";
    }

    // ---- 6. Final statements ----
    bank.printAllStatements();

    return 0;
}
