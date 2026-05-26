#ifndef ATM_USER_H
#define ATM_USER_H

#include <string>

namespace atm::model {
    static const std::string COMMON = "common";
    static const std::string ADMIN = "admin";

    struct User {
        int accountNumber;
        std::string name;
        std::string userType;
        int pin;
        double balance;
    };
}

#endif // ATM_USER_H
