#ifndef BANK_HPP
#define BANK_HPP

#include "BankAccount.hpp"
#include <unordered_map>
#include <memory>
#include <string>

/**
 * @class Bank
 * @brief Manages a collection of BankAccount objects.
 *
 * This class demonstrates a common real-world pattern: one "manager"
 * object owning and coordinating many smaller objects. It shows:
 *   - Using a map for fast lookup by account number
 *   - Using smart pointers (std::unique_ptr) to avoid manual memory management
 *   - Coordinating an operation (transfer) that touches two accounts at once
 */
class Bank {
public:
    /**
     * @brief Create a brand-new account and register it with the bank.
     * @return A reference to the newly created account.
     * @throws std::runtime_error if the account number is already used.
     */
    BankAccount& openAccount(const std::string& accountNumber,
                              const std::string& ownerName,
                              double initialBalance = 0.0);

    /**
     * @brief Look up an existing account by its account number.
     * @throws std::out_of_range if no account with that number exists.
     */
    BankAccount& getAccount(const std::string& accountNumber);

    /**
     * @brief Move money from one account to another.
     *
     * This is a good example of *composing* simpler operations
     * (withdraw + deposit) into a higher-level one, while keeping
     * things safe: if the withdrawal fails, the deposit never happens.
     *
     * @throws std::out_of_range if either account does not exist.
     * @throws std::runtime_error if the source account has insufficient funds.
     */
    void transfer(const std::string& fromAccountNumber,
                   const std::string& toAccountNumber,
                   double amount);

    /**
     * @brief Print statements for every account currently at the bank.
     */
    void printAllStatements() const;

    /**
     * @brief How many accounts the bank currently holds.
     */
    std::size_t accountCount() const;

private:
    // unique_ptr is used so the Bank "owns" each account and automatically
    // cleans up memory when accounts are removed or the Bank is destroyed.
    std::unordered_map<std::string, std::unique_ptr<BankAccount>> accounts_;
};

#endif // BANK_HPP
