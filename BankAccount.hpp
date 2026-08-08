#ifndef BANK_ACCOUNT_HPP
#define BANK_ACCOUNT_HPP

#include <string>
#include <vector>
#include <stdexcept>

/**
 * @class BankAccount
 * @brief Represents a single customer bank account.
 *
 * This class is intentionally kept simple so it's easy to read for
 * anyone learning C++ / object-oriented programming. It demonstrates:
 *   - Encapsulation (private data, public methods)
 *   - Basic error handling with exceptions
 *   - Keeping a transaction history (a small "log" of what happened)
 */
class BankAccount {
public:
    /**
     * @brief Construct a new BankAccount.
     * @param accountNumber A unique identifier for the account (e.g. "ACC1001").
     * @param ownerName     The name of the account holder.
     * @param initialBalance Starting balance. Must not be negative.
     *
     * @throws std::invalid_argument if initialBalance is negative.
     */
    BankAccount(std::string accountNumber, std::string ownerName, double initialBalance = 0.0);

    // ---- Core operations ----

    /**
     * @brief Add money to the account.
     * @param amount Must be a positive number.
     * @throws std::invalid_argument if amount <= 0.
     */
    void deposit(double amount);

    /**
     * @brief Remove money from the account.
     * @param amount Must be positive and not exceed the current balance.
     * @throws std::invalid_argument if amount <= 0.
     * @throws std::runtime_error if there are insufficient funds.
     */
    void withdraw(double amount);

    // ---- Read-only accessors (also called "getters") ----

    double getBalance() const;
    const std::string& getAccountNumber() const;
    const std::string& getOwnerName() const;

    /**
     * @brief Get a human-readable log of every deposit/withdrawal made so far.
     */
    const std::vector<std::string>& getTransactionHistory() const;

    /**
     * @brief Print a neatly formatted statement (balance + history) to std::cout.
     */
    void printStatement() const;

private:
    std::string accountNumber_;
    std::string ownerName_;
    double balance_;
    std::vector<std::string> transactionHistory_;

    /**
     * @brief Internal helper that records a line of text into transactionHistory_.
     *        Keeping this logic in one place avoids repeating code (DRY principle).
     */
    void logTransaction(const std::string& description);
};

#endif // BANK_ACCOUNT_HPP
