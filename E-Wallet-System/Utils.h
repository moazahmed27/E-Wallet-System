#define _CRT_SECURE_NO_WARNINGS
#pragma once
#include <string>
#include <sstream>
#include <iomanip>
#include <ctime>
#include <algorithm>

using namespace std;

namespace Utils {
    // Format currency amounts
    inline std::string formatMoney(double amount) {
        std::stringstream ss;
        ss << "$" << std::fixed << std::setprecision(2) << amount;
        return ss.str();
    }

    // Format timestamps
    inline std::string formatTimestamp(const std::time_t& time) {
        char buffer[26];
        struct tm timeinfo;
        localtime_s(&timeinfo, &time);
        ctime_s(buffer, sizeof(buffer), &time);
        std::string timeStr(buffer);
        if (!timeStr.empty() && timeStr.back() == '\n') {
            timeStr.pop_back();
        }
        return timeStr;
    }

    // Input validation
    inline bool isValidAmount(double amount) {
        return amount > 0 && amount < 1000000000.0; // $1B limit
    }

    inline bool isValidUsername(const std::string& username) {
        if (username.length() < 3 || username.length() > 20) return false;

        // Username must start with a letter
        if (!std::isalpha(username[0])) return false;

        // Can only contain letters, numbers, and underscores
        return std::all_of(username.begin(), username.end(),
            [](char c) { return std::isalnum(c) || c == '_'; });
    }

    inline bool isValidPassword(const std::string& password) {
        if (password.length() < 8) return false;

        bool hasUpper = false;
        bool hasLower = false;
        bool hasDigit = false;

        for (char c : password) {
            if (std::isupper(c)) hasUpper = true;
            if (std::islower(c)) hasLower = true;
            if (std::isdigit(c)) hasDigit = true;
        }

        return hasUpper && hasLower && hasDigit;
    }
}