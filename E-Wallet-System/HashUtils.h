#pragma once
#include <string>
#include <functional>
#include <sstream>
#include <iomanip>

using namespace std;

class HashUtils {
public:
    static std::string hashPassword(const std::string& password) {
        std::hash<std::string> hasher;
        size_t hashValue = hasher(password);
        std::stringstream ss;
        ss << std::hex << hashValue;
        return ss.str();
    }
};