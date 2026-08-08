#include "BankAccount.hpp"
#include <iostream>
#include <iomanip>
#include <sstream>

// ---------------------------------------------------------------------------
// Constructor
// ---------------------------------------------------------------------------
BankAccount::BankAccount(std::string accountNumber, std::string ownerName, double initialBalance)
    : accountNumber_(std::move(accountNumber)),
      ownerName_(std::move(ownerName)),
      balance_(0.0) // we start at 0 and deposit below so the transaction gets logged
{
    if (initialBalance < 0.0) {
        throw std::invalid_argument("Initial balance cannot be negative.");
    }

    if (initialBalance > 0.0) {
        deposit(initialBalance);
    } else {
        logTransaction("Account opened with balance 0.00");
    }
}

// ---------------------------------------------------------------------------
// deposit()
// ---------------------------------------------------------------------------
void BankAccount::deposit(double amount) {
    if (amount <= 0.0) {
        throw std::invalid_argument("Deposit amount must be positive.");
    }

    balance_ += amount;

    std::ostringstream oss;
    oss << "Deposited " << std::fixed << std::setprecision(2) << amount
        << " | New balance: " << balance_;
    logTransaction(oss.str());
}

// ---------------------------------------------------------------------------
// withdraw()
// ---------------------------------------------------------------------------
void BankAccount::withdraw(double amount) {
    if (amount <= 0.0) {
        throw std::invalid_argument("Withdrawal amount must be positive.");
    }
    if (amount > balance_) {
        throw std::runtime_error("Insufficient funds for withdrawal.");
    }

    balance_ -= amount;

    std::ostringstream oss;
    oss << "Withdrew " << std::fixed << std::setprecision(2) << amount
        << " | New balance: " << balance_;
    logTransaction(oss.str());
}

// ---------------------------------------------------------------------------
// Accessors
// ---------------------------------------------------------------------------
double BankAccount::getBalance() const {
    return balance_;
}

const std::string& BankAccount::getAccountNumber() const {
    return accountNumber_;
}

const std::string& BankAccount::getOwnerName() const {
    return ownerName_;
}

const std::vector<std::string>& BankAccount::getTransactionHistory() const {
    return transactionHistory_;
}

// ---------------------------------------------------------------------------
// printStatement()
// ---------------------------------------------------------------------------
void BankAccount::printStatement() const {
    std::cout << "==============================================\n";
    std::cout << "Statement for account: " << accountNumber_ << " (" << ownerName_ << ")\n";
    std::cout << "----------------------------------------------\n";
    for (const auto& entry : transactionHistory_) {
        std::cout << "  - " << entry << '\n';
    }
    std::cout << "----------------------------------------------\n";
    std::cout << "Current balance: " << std::fixed << std::setprecision(2) << balance_ << '\n';
    std::cout << "==============================================\n";
}

// ---------------------------------------------------------------------------
// logTransaction() - private helper
// ---------------------------------------------------------------------------
void BankAccount::logTransaction(const std::string& description) {
    transactionHistory_.push_back(description);
}
