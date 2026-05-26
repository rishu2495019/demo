#include "file_utils.h"
#include <fstream>
#include <sstream>

namespace atm::storage {

bool loadUsers(std::vector<atm::model::User>& users, const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        return false;
    }

    users.clear();
    std::string line;
    while (std::getline(file, line)) {
        if (line.empty()) {
            continue;
        }

        std::stringstream ss(line);
        std::string token;
        atm::model::User user;

        if (!std::getline(ss, token, ',')) continue;
        user.accountNumber = std::stoi(token);

        if (!std::getline(ss, user.name, ',')) continue;
        if (!std::getline(ss, user.userType, ',')) continue;

        if (!std::getline(ss, token, ',')) continue;
        user.pin = std::stoi(token);

        if (!std::getline(ss, token, ',')) continue;
        user.balance = std::stod(token);

        users.push_back(user);
    }

    return !users.empty();
}

bool saveUsers(const std::vector<atm::model::User>& users, const std::string& filename) {
    std::ofstream file(filename, std::ios::trunc);
    if (!file.is_open()) {
        return false;
    }

    for (const auto& user : users) {
        file << user.accountNumber << ','
             << user.name << ','
             << user.userType << ','
             << user.pin << ','
             << user.balance << '\n';
    }

    return true;
}

} // namespace atm::storage
