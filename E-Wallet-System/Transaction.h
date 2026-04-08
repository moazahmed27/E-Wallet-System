#pragma once
#include <string>
#include <ctime>
#include <iomanip>

using namespace std;

enum class TransactionType {
    TRANSFER,        // Regular transfer between users
    WITHDRAWAL,      // Money taken out (negative adjustment)
    INITIAL_DEPOSIT, // Initial balance when account created
    SYSTEM_ADJUST    // Admin balance adjustment
};

class Transaction {
private:
    std::string sender;
    std::string receiver;
    double amount;
    std::string description;
    std::time_t timestamp;
    TransactionType type;
    std::string transactionId;

public:
    Transaction(
        const std::string& sender,
        const std::string& receiver,
        double amount,
        const std::string& description = "",
        TransactionType type = TransactionType::TRANSFER,
        std::time_t timestamp = std::time(nullptr)
    );

    // Getters
    std::string getSender() const;
    std::string getReceiver() const;
    double getAmount() const;
    std::time_t getTimestamp() const;
    TransactionType getType() const;
    std::string getTransactionId() const;
    std::string getDescription() const;

    // Formatting methods
    std::string getFormattedTimestamp() const;
    std::string getFormattedAmount() const;
    std::string toString() const;

    // Operators for container usage
    bool operator<(const Transaction& other) const {
        return timestamp < other.timestamp;
    }
    bool operator>(const Transaction& other) const {
        return timestamp > other.timestamp;
    }

    // Setters for sender and receiver (for admin username change)
    void setSender(const std::string& newSender) { sender = newSender; }
    void setReceiver(const std::string& newReceiver) { receiver = newReceiver; }
};