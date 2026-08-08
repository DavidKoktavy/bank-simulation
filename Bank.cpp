#include "Bank.hpp"
#include <iostream>
#include <stdexcept>

// ---------------------------------------------------------------------------
// openAccount()
// ---------------------------------------------------------------------------
BankAccount& Bank::openAccount(const std::string& accountNumber,
                                const std::string& ownerName,
                                double initialBalance) {
    if (accounts_.find(accountNumber) != accounts_.end()) {
        throw std::runtime_error("Account number already exists: " + accountNumber);
    }

    // std::make_unique creates the BankAccount on the heap and wraps it
    // in a unique_ptr, so we never have to call `delete` ourselves.
    auto account = std::make_unique<BankAccount>(accountNumber, ownerName, initialBalance);
    BankAccount& ref = *account; // keep a reference to return before we move it into the map

    accounts_[accountNumber] = std::move(account);
    return ref;
}

// ---------------------------------------------------------------------------
// getAccount()
// ---------------------------------------------------------------------------
BankAccount& Bank::getAccount(const std::string& accountNumber) {
    auto it = accounts_.find(accountNumber);
    if (it == accounts_.end()) {
        throw std::out_of_range("No account found with number: " + accountNumber);
    }
    return *(it->second);
}

// ---------------------------------------------------------------------------
// transfer()
// ---------------------------------------------------------------------------
void Bank::transfer(const std::string& fromAccountNumber,
                     const std::string& toAccountNumber,
                     double amount) {
    BankAccount& from = getAccount(fromAccountNumber); // throws if not found
    BankAccount& to = getAccount(toAccountNumber);      // throws if not found

    // withdraw() will throw (and stop execution here) if funds are
    // insufficient, so `to.deposit()` below only runs on success.
    from.withdraw(amount);
    to.deposit(amount);
}

// ---------------------------------------------------------------------------
// printAllStatements()
// ---------------------------------------------------------------------------
void Bank::printAllStatements() const {
    for (const auto& [accountNumber, accountPtr] : accounts_) {
        accountPtr->printStatement();
    }
}

// ---------------------------------------------------------------------------
// accountCount()
// ---------------------------------------------------------------------------
std::size_t Bank::accountCount() const {
    return accounts_.size();
}
