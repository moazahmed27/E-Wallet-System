#pragma once
#include <string>
#include <vector>
#include <list>
#include <stack>
#include <queue>
#include <unordered_set>
#include <utility>
#include <ctime>
#include <functional>
#include <sstream>
#include <iomanip>

using namespace std;

class User {
private:
    string username;
    string passwordHash; // Store hashed password
    double balance;
    bool isAdmin;
    bool isActive;
    int failedLoginAttempts = 0;
    bool isLocked = false;

    vector<pair<string, double>> transactionHistory;
    list<pair<string, double>> pendingTransactions;
    stack<pair<string, double>> recentActions;

    unordered_set<string> trustedUsers;
    queue<string> notifications;

public:
    User(const string& username = "",
        const string& password = "",
        bool isAdmin = false);

    // Authentication
    bool login(const string& attemptedPassword);
    bool changePassword(const string& oldPassword, const string& newPassword);

    // Money operations
    bool sendMoney(double amount);
    void receiveMoney(double amount);

    // Transaction history
    void addTransaction(const string& description, double amount);

    // Getters
    string getUsername() const;
    double getBalance() const;
    bool getIsAdmin() const;
    bool getIsActive() const;
    bool getIsLocked() const;
    const vector<pair<string, double>>& getTransactionHistory() const;

    // Setters
    void setBalance(double newBalance);
    void setActive(bool active);

    // New methods using additional data structures
    void addTrustedUser(const string& trusted);
    void removeTrustedUser(const string& trusted);
    bool isTrustedUser(const string& user) const;

    void addPendingTransaction(const string& desc, double amount);
    void confirmPendingTransaction();
    void rejectPendingTransaction();

    void pushRecentAction(const string& action, double amount);
    bool undoLastAction();

    void addNotification(const string& message);
    vector<string> getNotifications();

    // Getters for new data structures
    const list<pair<string, double>>& getPendingTransactions() const;
    vector<pair<string, double>> getRecentActions(int count) const;
    vector<string> getTrustedUsers() const;

    // Lockout
    void unlockAccount();
    void resetFailedLoginAttempts();

    // For save/load
    string getPasswordHash() const { return passwordHash; }

    // Admin edit methods
    void setUsername(const string& newUsername);
    void setPasswordHash(const string& hash);
};