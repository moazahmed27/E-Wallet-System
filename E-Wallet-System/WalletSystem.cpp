#define _CRT_SECURE_NO_WARNINGS
#include "WalletSystem.h"
#include "Utils.h"
#include "HashUtils.h"
#include <fstream>
#include <iostream>
#include <sstream>
#include <iomanip>
#include <algorithm>
#include <map>

using namespace std;

WalletSystem::WalletSystem() : currentUser(nullptr) {
    createSystemBankAccount();
}

void WalletSystem::createSystemBankAccount() {
    if (users.find(SYSTEM_BANK) == users.end()) {
        User systemBank(SYSTEM_BANK, "system123", true);
        systemBank.setBalance(1000000.0);
        users[SYSTEM_BANK] = systemBank;
        activeUsers.insert(SYSTEM_BANK);
    }
}

bool WalletSystem::registerUser(const string& username, const string& password, bool isAdmin) {
    if (!Utils::isValidUsername(username)) throw WalletException("Invalid username format");
    if (!Utils::isValidPassword(password)) throw WalletException("Invalid password format");
    if (users.find(username) != users.end()) throw WalletException("Username already exists");

    User newUser(username, password, isAdmin);
    newUser.setBalance(INITIAL_BALANCE);
    users[username] = newUser;
    activeUsers.insert(username);

    recordTransaction(SYSTEM_BANK, username, INITIAL_BALANCE, "Initial account balance", TransactionType::INITIAL_DEPOSIT);

    autoSave();
    return true;
}

bool WalletSystem::login(const string& username, const string& password) {
    auto it = users.find(username);
    if (it == users.end()) throw UserNotFoundException(username);

    if (!it->second.login(password)) throw WalletException("Invalid password or account is suspended");

    currentUser = &(it->second);
    return true;
}

void WalletSystem::logout() {
    currentUser = nullptr;
}

bool WalletSystem::sendMoney(const string& recipient, double amount, const string& description) {
    if (!currentUser) throw WalletException("No user logged in");
    if (!Utils::isValidAmount(amount)) throw WalletException("Invalid amount");

    auto recipientIt = users.find(recipient);
    if (recipientIt == users.end()) throw UserNotFoundException(recipient);
    if (currentUser->getBalance() < amount) throw InsufficientFundsException();
    if (!isUserActive(recipient)) throw WalletException("Cannot send money to suspended user");

    if (currentUser->sendMoney(amount)) {
        recipientIt->second.receiveMoney(amount);
        recordTransaction(currentUser->getUsername(), recipient, amount, description);

        // Notify recipient
        recipientIt->second.addNotification(
            "Received " + Utils::formatMoney(amount) + " from " + currentUser->getUsername()
        );

        autoSave();
        return true;
    }
    return false;
}

bool WalletSystem::requestMoney(const string& sender, double amount, const string& description) {
    if (!currentUser) throw WalletException("No user logged in");
    if (!Utils::isValidAmount(amount)) throw WalletException("Invalid amount");
    if (users.find(sender) == users.end()) throw UserNotFoundException(sender);

    PendingRequest request{
        currentUser->getUsername(),
        sender,
        amount,
        time(nullptr),
        description
    };

    pendingRequests.push(request);

    users[sender].addNotification(
        "Money request from " + currentUser->getUsername() +
        " for " + Utils::formatMoney(amount)
    );

    return true;
}

vector<Transaction> WalletSystem::getTransactionHistory() const {
    if (!currentUser) throw WalletException("No user logged in");

    vector<Transaction> userTransactions;
    copy_if(transactions.begin(), transactions.end(),
        back_inserter(userTransactions),
        [this](const Transaction& t) {
            return t.getSender() == currentUser->getUsername() ||
                t.getReceiver() == currentUser->getUsername();
        });

    return userTransactions;
}

vector<Transaction> WalletSystem::getUserTransactions(const string& username) const {
    if (!isAdmin()) throw WalletException("Admin privileges required");
    if (users.find(username) == users.end()) throw UserNotFoundException(username);

    vector<Transaction> userTransactions;
    copy_if(transactions.begin(), transactions.end(),
        back_inserter(userTransactions),
        [&username](const Transaction& t) {
            return t.getSender() == username ||
                t.getReceiver() == username;
        });

    return userTransactions;
}

vector<PendingRequest> WalletSystem::getPendingRequests() const {
    if (!currentUser) throw WalletException("No user logged in");

    vector<PendingRequest> requests;
    priority_queue<PendingRequest> tempQueue = pendingRequests;

    while (!tempQueue.empty()) {
        if (tempQueue.top().senderId == currentUser->getUsername()) {
            requests.push_back(tempQueue.top());
        }
        tempQueue.pop();
    }

    return requests;
}

bool WalletSystem::approvePendingRequest(const string& requesterId) {
    if (!currentUser) throw WalletException("No user logged in");

    priority_queue<PendingRequest> tempQueue;
    bool found = false;
    PendingRequest approvedRequest;

    while (!pendingRequests.empty()) {
        PendingRequest request = pendingRequests.top();
        pendingRequests.pop();

        if (!found && request.senderId == currentUser->getUsername() &&
            request.requesterId == requesterId) {
            found = true;
            approvedRequest = request;
        }
        else {
            tempQueue.push(request);
        }
    }

    pendingRequests = tempQueue;

    if (found) {
        bool result = sendMoney(requesterId, approvedRequest.amount,
            "Approved request: " + approvedRequest.description);
        autoSave();
        return result;
    }

    throw WalletException("Request not found");
}

bool WalletSystem::rejectPendingRequest(const string& requesterId) {
    if (!currentUser) throw WalletException("No user logged in");

    priority_queue<PendingRequest> tempQueue;
    bool found = false;

    while (!pendingRequests.empty()) {
        PendingRequest request = pendingRequests.top();
        pendingRequests.pop();

        if (!found && request.senderId == currentUser->getUsername() &&
            request.requesterId == requesterId) {
            found = true;
            users[requesterId].addNotification(
                "Money request for " + Utils::formatMoney(request.amount) + " was rejected"
            );
        }
        else {
            tempQueue.push(request);
        }
    }

    pendingRequests = tempQueue;
    autoSave();
    return found;
}

bool WalletSystem::changePassword(const string& oldPassword, const string& newPassword) {
    if (!currentUser) throw WalletException("No user logged in");
    bool result = currentUser->changePassword(oldPassword, newPassword);
    if (result) {
        currentUser->addNotification("Your password was changed successfully.");
        autoSave();
    }
    return result;
}

double WalletSystem::getBalance() const {
    if (!currentUser) throw WalletException("No user logged in");
    return currentUser->getBalance();
}

double WalletSystem::getSystemBankBalance() const {
    if (!isAdmin()) throw WalletException("Admin privileges required");

    auto it = users.find(SYSTEM_BANK);
    if (it != users.end()) {
        return it->second.getBalance();
    }
    return 0.0;
}

bool WalletSystem::isAdmin() const {
    return currentUser && currentUser->getIsAdmin();
}

vector<string> WalletSystem::getAllUsers() const {
    vector<string> userList;
    for (const auto& pair : users) {
        if (pair.first != SYSTEM_BANK) {
            userList.push_back(pair.first);
        }
    }
    return userList;
}

vector<pair<string, double>> WalletSystem::getAllUsersWithBalances() const {
    if (!isAdmin()) throw WalletException("Admin privileges required");

    vector<pair<string, double>> userBalances;
    for (const auto& pair : users) {
        if (pair.first != SYSTEM_BANK) {
            userBalances.emplace_back(pair.first, pair.second.getBalance());
        }
    }
    return userBalances;
}

bool WalletSystem::suspendUser(const string& username) {
    if (!isAdmin()) throw WalletException("Admin privileges required");
    if (username == SYSTEM_BANK) throw WalletException("Cannot suspend system bank account");

    auto it = users.find(username);
    if (it == users.end()) throw UserNotFoundException(username);

    it->second.setActive(false);
    activeUsers.erase(username);
    it->second.addNotification("Your account has been suspended by an admin.");
    autoSave();
    return true;
}

bool WalletSystem::activateUser(const string& username) {
    if (!isAdmin()) throw WalletException("Admin privileges required");

    auto it = users.find(username);
    if (it == users.end()) throw UserNotFoundException(username);

    it->second.setActive(true);
    activeUsers.insert(username);
    it->second.addNotification("Your account has been re-activated by an admin.");
    autoSave();
    return true;
}

bool WalletSystem::adjustBalance(const string& username, double newBalance) {
    if (!isAdmin()) throw WalletException("Admin privileges required");
    if (username == SYSTEM_BANK) throw WalletException("Cannot adjust system bank balance directly");
    if (newBalance < 0) throw WalletException("Balance cannot be negative");

    auto it = users.find(username);
    if (it == users.end()) throw UserNotFoundException(username);

    double oldBalance = it->second.getBalance();
    double adjustment = newBalance - oldBalance;

    it->second.setBalance(newBalance);

    if (adjustment != 0) {
        string description = adjustment > 0 ?
            "Admin balance increase" : "Admin balance decrease";

        recordTransaction(
            SYSTEM_BANK,
            username,
            abs(adjustment),
            description,
            adjustment > 0 ? TransactionType::SYSTEM_ADJUST : TransactionType::WITHDRAWAL
        );

        it->second.addNotification(
            "Your balance was adjusted by " + Utils::formatMoney(adjustment) +
            " by admin"
        );

        autoSave();
    }

    return true;
}

bool WalletSystem::isUserActive(const string& username) const {
    return activeUsers.find(username) != activeUsers.end();
}

void WalletSystem::recordTransaction(
    const string& sender,
    const string& receiver,
    double amount,
    const string& description,
    TransactionType type
) {
    transactions.emplace_back(sender, receiver, amount, description, type);

    std::time_t now = std::time(nullptr);
    struct tm timeinfo;
    localtime_s(&timeinfo, &now);
    hourlyTransactionCount[timeinfo.tm_hour]++;
}

bool WalletSystem::saveToFile(const string& filename) const {
    try {
        ofstream file(filename);
        if (!file.is_open()) {
            return false;
        }

        file << users.size() - 1 << "\n";
        for (const auto& [username, user] : users) {
            if (username != SYSTEM_BANK) {
                file << username << "\n"
                    << user.getPasswordHash() << "\n"
                    << user.getBalance() << "\n"
                    << user.getIsAdmin() << "\n"
                    << (activeUsers.find(username) != activeUsers.end()) << "\n";
            }
        }

        file << transactions.size() << "\n";
        for (const auto& trans : transactions) {
            file << trans.getSender() << "\n"
                << trans.getReceiver() << "\n"
                << trans.getAmount() << "\n"
                << trans.getDescription() << "\n"
                << static_cast<int>(trans.getType()) << "\n"
                << trans.getTimestamp() << "\n";
        }

        priority_queue<PendingRequest> tempQueue = pendingRequests;
        file << tempQueue.size() << "\n";
        while (!tempQueue.empty()) {
            const auto& req = tempQueue.top();
            file << req.requesterId << "\n"
                << req.senderId << "\n"
                << req.amount << "\n"
                << req.description << "\n"
                << req.timestamp << "\n";
            tempQueue.pop();
        }

        file.close();
        return true;
    }
    catch (...) {
        return false;
    }
}

bool WalletSystem::loadFromFile(const string& filename) {
    try {
        ifstream file(filename);
        if (!file.is_open()) {
            return false;
        }

        users.clear();
        transactions.clear();
        activeUsers.clear();
        while (!pendingRequests.empty()) pendingRequests.pop();
        currentUser = nullptr;

        createSystemBankAccount();

        size_t userCount;
        file >> userCount;
        file.ignore();

        for (size_t i = 0; i < userCount; i++) {
            string username, passwordHash;
            double balance;
            bool isAdmin, isActive;

            getline(file, username);
            getline(file, passwordHash);
            file >> balance;
            file >> isAdmin;
            file >> isActive;
            file.ignore();

            User user(username, "", isAdmin);
            user.setPasswordHash(passwordHash);
            user.setBalance(balance);
            users[username] = user;
            if (isActive) {
                activeUsers.insert(username);
            }
        }

        size_t transCount;
        file >> transCount;
        file.ignore();

        for (size_t i = 0; i < transCount; i++) {
            string sender, receiver, description;
            double amount;
            int type;
            time_t timestamp;

            getline(file, sender);
            getline(file, receiver);
            file >> amount;
            file.ignore();
            getline(file, description);
            file >> type;
            file >> timestamp;
            file.ignore();

            Transaction trans(sender, receiver, amount, description,
                static_cast<TransactionType>(type), timestamp);
            transactions.push_back(trans);
        }

        size_t reqCount;
        file >> reqCount;
        file.ignore();

        for (size_t i = 0; i < reqCount; i++) {
            PendingRequest req;
            getline(file, req.requesterId);
            getline(file, req.senderId);
            file >> req.amount;
            file.ignore();
            getline(file, req.description);
            file >> req.timestamp;
            file.ignore();

            pendingRequests.push(req);
        }

        file.close();
        return true;
    }
    catch (...) {
        return false;
    }
}

vector<string> WalletSystem::getNotifications() {
    if (!currentUser) throw WalletException("No user logged in");
    return currentUser->getNotifications();
}

void WalletSystem::autoSave() const {
    if (!autoSaveFile.empty()) {
        saveToFile(autoSaveFile);
    }
}

bool WalletSystem::deleteUser(const string& username) {
    if (!isAdmin()) throw WalletException("Admin privileges required");
    if (username == SYSTEM_BANK) throw WalletException("Cannot delete system bank account");
    auto it = users.find(username);
    if (it == users.end()) throw UserNotFoundException(username);

    users.erase(it);
    activeUsers.erase(username);
    transactions.erase(
        remove_if(transactions.begin(), transactions.end(),
            [&](const Transaction& t) {
                return t.getSender() == username || t.getReceiver() == username;
            }),
        transactions.end()
    );
    priority_queue<PendingRequest> newQueue;
    while (!pendingRequests.empty()) {
        auto req = pendingRequests.top();
        pendingRequests.pop();
        if (req.requesterId != username && req.senderId != username)
            newQueue.push(req);
    }
    pendingRequests = newQueue;
    autoSave();
    return true;
}

vector<pair<string, int>> WalletSystem::getTopRecipients(int topN) const {
    if (!currentUser) throw WalletException("No user logged in");
    map<string, int> recipientCount;
    for (const auto& t : transactions) {
        if (t.getSender() == currentUser->getUsername()) {
            recipientCount[t.getReceiver()]++;
        }
    }
    vector<pair<string, int>> vec(recipientCount.begin(), recipientCount.end());
    sort(vec.begin(), vec.end(), [](auto& a, auto& b) { return b.second < a.second; });
    if (vec.size() > topN) vec.resize(topN);
    return vec;
}

bool WalletSystem::isUserLocked(const string& username) const {
    auto it = users.find(username);
    if (it == users.end()) throw UserNotFoundException(username);
    return it->second.getIsLocked();
}

bool WalletSystem::unlockUser(const string& username) {
    if (!isAdmin()) throw WalletException("Admin privileges required");
    auto it = users.find(username);
    if (it == users.end()) throw UserNotFoundException(username);
    it->second.unlockAccount();
    it->second.addNotification("Your account has been unlocked by an admin.");
    autoSave();
    return true;
}

//bool WalletSystem::addFriend(const string& friendUsername) {
//    // TODO: Implement actual logic
//    return false;
//}

//bool WalletSystem::removeFriend(const string& friendUsername) {
//    // TODO: Implement actual logic
//    return false;
//}

//bool WalletSystem::blockUser(const string& username) {
//    // TODO: Implement actual logic
//    return false;
//}

//bool WalletSystem::unblockUser(const string& username) {
//    // TODO: Implement actual logic
//    return false;
//}
//
//bool WalletSystem::isBlocked(const string& username) const {
//    // TODO: Implement actual logic
//    return false;
//}

// --- Methods required by new GUI ---
bool WalletSystem::isCurrentUserAdmin() const {
    return currentUser && currentUser->getIsAdmin();
}

string WalletSystem::getCurrentUsername() const {
    return currentUser ? currentUser->getUsername() : "";
}

double WalletSystem::getCurrentUserBalance() const {
    return currentUser ? currentUser->getBalance() : 0.0;
}

vector<Transaction> WalletSystem::getCurrentUserTransactions() const {
    vector<Transaction> userTransactions;
    if (!currentUser) return userTransactions;
    for (const auto& t : transactions) {
        if (t.getSender() == currentUser->getUsername() || t.getReceiver() == currentUser->getUsername()) {
            userTransactions.push_back(t);
        }
    }
    return userTransactions;
}

//vector<string> WalletSystem::getCurrentUserFriends() const {
//    // TODO: Replace with actual friends logic if implemented
//    return {};
//}
//
//vector<string> WalletSystem::getCurrentUserBlocked() const {
//    // TODO: Replace with actual blocked users logic if implemented
//    return {};
//}

double WalletSystem::getSystemBalance() const {
    auto it = users.find(SYSTEM_BANK);
    if (it != users.end()) {
        return it->second.getBalance();
    }
    return 0.0;
}

int WalletSystem::getTotalUsers() const {
    int count = 0;
    for (const auto& pair : users) {
        if (pair.first != SYSTEM_BANK) ++count;
    }
    return count;
}

int WalletSystem::getTotalTransactions() const {
    return static_cast<int>(transactions.size());
}

vector<string> WalletSystem::getSystemStats() const {
    vector<string> stats;
    stats.push_back("(Example stat) Most active user: N/A");
    stats.push_back("(Example stat) Largest transaction: N/A");
    // TODO: Add real statistics if needed
    return stats;
}

bool WalletSystem::adminAddUser(const string& username, const string& password, bool makeAdmin) {
    if (!isAdmin()) throw WalletException("Admin privileges required");
    if (!Utils::isValidUsername(username)) throw WalletException("Invalid username format");
    if (!Utils::isValidPassword(password)) throw WalletException("Invalid password format");
    if (users.find(username) != users.end()) throw WalletException("Username already exists");

    User newUser(username, password, makeAdmin);
    newUser.setBalance(INITIAL_BALANCE);
    users[username] = newUser;
    activeUsers.insert(username);
    recordTransaction(SYSTEM_BANK, username, INITIAL_BALANCE, "Initial account balance", TransactionType::INITIAL_DEPOSIT);
    autoSave();
    return true;
}

bool WalletSystem::adminEditUsername(const string& oldUsername, const string& newUsername) {
    if (!isAdmin()) throw WalletException("Admin privileges required");
    if (!Utils::isValidUsername(newUsername)) throw WalletException("Invalid new username format");
    if (users.find(newUsername) != users.end()) throw WalletException("New username already exists");
    auto it = users.find(oldUsername);
    if (it == users.end()) throw UserNotFoundException(oldUsername);
    User userCopy = it->second;
    userCopy.setUsername(newUsername);
    users.erase(it);
    users[newUsername] = userCopy;
    if (activeUsers.find(oldUsername) != activeUsers.end()) {
        activeUsers.erase(oldUsername);
        activeUsers.insert(newUsername);
    }
    // Update transactions
    for (auto& t : transactions) {
        if (t.getSender() == oldUsername) t.setSender(newUsername);
        if (t.getReceiver() == oldUsername) t.setReceiver(newUsername);
    }
    autoSave();
    return true;
}

bool WalletSystem::adminEditPassword(const string& username, const string& newPassword) {
    if (!isAdmin()) throw WalletException("Admin privileges required");
    if (!Utils::isValidPassword(newPassword)) throw WalletException("Invalid password format");
    auto it = users.find(username);
    if (it == users.end()) throw UserNotFoundException(username);
    it->second.setPasswordHash(HashUtils::hashPassword(newPassword));
    it->second.addNotification("Your password was reset by an admin.");
    autoSave();
    return true;
}