#include "atm.h"
#include "file_utils.h"
#include "user.h"

#include <algorithm>
#include <iomanip>
#include <iostream>
#include <limits>
#include <string>
#include <vector>

namespace atm::workflow {

static const std::string DATA_FILE = "atm_users.txt";
static std::vector<atm::model::User> users;

bool saveData() {
    return atm::storage::saveUsers(users, DATA_FILE);
}

bool loadData() {
    return atm::storage::loadUsers(users, DATA_FILE);
}

atm::model::User* findUser(int accountNumber) {
    for (auto& user : users) {
        if (user.accountNumber == accountNumber) {
            return &user;
        }
    }
    return nullptr;
}

int getIntegerInput(const std::string& prompt) {
    int value;
    while (true) {
        std::cout << prompt;
        if (std::cin >> value) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return value;
        }
        std::cout << "Invalid input. Please enter a number.\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}

double getDoubleInput(const std::string& prompt) {
    double value;
    while (true) {
        std::cout << prompt;
        if (std::cin >> value) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return value;
        }
        std::cout << "Invalid input. Please enter a valid amount.\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}

std::string readLine(const std::string& prompt) {
    std::string input;
    std::cout << prompt;
    std::getline(std::cin, input);
    return input;
}

void pause() {
    std::cout << "Press Enter to continue...";
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

void initializeData() {
    if (!loadData() || users.empty()) {
        users = {
            {1001, "Admin User", atm::model::ADMIN, 4321, 0.0},
            {2001, "Alice Common", atm::model::COMMON, 1111, 1500.0},
            {2002, "Bob Common", atm::model::COMMON, 2222, 2450.5}
        };
        saveData();
    }
}

void showUserSummary(const atm::model::User& user) {
    std::cout << "\nAccount: " << user.accountNumber << " | Name: " << user.name
              << " | Type: " << user.userType << " | Balance: $" << std::fixed << std::setprecision(2)
              << user.balance << "\n";
}

void listAllUsers() {
    std::cout << "\n--- Registered Users ---\n";
    for (const auto& user : users) {
        showUserSummary(user);
    }
}

void addCommonUser() {
    int accountNumber = getIntegerInput("Enter new account number: ");
    if (findUser(accountNumber) != nullptr) {
        std::cout << "Account number already exists.\n";
        return;
    }

    std::string name = readLine("Enter account holder name: ");
    int pin = getIntegerInput("Set 4-digit PIN: ");
    double balance = getDoubleInput("Initial deposit amount: ");

    atm::model::User newUser{accountNumber, name, atm::model::COMMON, pin, balance};
    users.push_back(newUser);
    saveData();
    std::cout << "New common user account created successfully.\n";
}

void removeUser() {
    int accountNumber = getIntegerInput("Enter account number to delete: ");
    auto it = std::remove_if(users.begin(), users.end(), [accountNumber](const atm::model::User& user) {
        return user.accountNumber == accountNumber && user.userType == atm::model::COMMON;
    });

    if (it == users.end()) {
        std::cout << "Common user not found or cannot delete admin account.\n";
        return;
    }

    users.erase(it, users.end());
    saveData();
    std::cout << "User removed from the system.\n";
}

void updatePin(atm::model::User& user) {
    int currentPin = getIntegerInput("Enter current PIN: ");
    if (currentPin != user.pin) {
        std::cout << "Incorrect PIN.\n";
        return;
    }

    int newPin = getIntegerInput("Enter new PIN: ");
    user.pin = newPin;
    saveData();
    std::cout << "PIN updated successfully.\n";
}

void commonDeposit(atm::model::User& user) {
    double amount = getDoubleInput("Deposit amount: ");
    if (amount <= 0) {
        std::cout << "Deposit amount must be positive.\n";
        return;
    }

    user.balance += amount;
    saveData();
    std::cout << "Deposit completed. New balance: $" << std::fixed << std::setprecision(2) << user.balance << "\n";
}

void commonWithdraw(atm::model::User& user) {
    double amount = getDoubleInput("Withdraw amount: ");
    if (amount <= 0 || amount > user.balance) {
        std::cout << "Invalid withdrawal amount or insufficient funds.\n";
        return;
    }

    user.balance -= amount;
    saveData();
    std::cout << "Withdrawal completed. Remaining balance: $" << std::fixed << std::setprecision(2) << user.balance << "\n";
}

void commonBalance(const atm::model::User& user) {
    std::cout << "\nCurrent Balance: $" << std::fixed << std::setprecision(2) << user.balance << "\n";
}

void commonMenu(atm::model::User& user) {
    while (true) {
        std::cout << "\n--- Common User Menu ---\n"
                  << "1. View Balance\n"
                  << "2. Deposit\n"
                  << "3. Withdraw\n"
                  << "4. Change PIN\n"
                  << "5. Logout\n"
                  << "Choose an option: ";

        int choice = getIntegerInput("");
        switch (choice) {
            case 1:
                commonBalance(user);
                break;
            case 2:
                commonDeposit(user);
                break;
            case 3:
                commonWithdraw(user);
                break;
            case 4:
                updatePin(user);
                break;
            case 5:
                return;
            default:
                std::cout << "Invalid choice.\n";
        }
    }
}

void adminMenu() {
    while (true) {
        std::cout << "\n--- Admin Menu ---\n"
                  << "1. List all users\n"
                  << "2. Create common user account\n"
                  << "3. Delete common user account\n"
                  << "4. Reset user PIN\n"
                  << "5. Logout\n"
                  << "Choose an option: ";

        int choice = getIntegerInput("");
        switch (choice) {
            case 1:
                listAllUsers();
                break;
            case 2:
                addCommonUser();
                break;
            case 3:
                removeUser();
                break;
            case 4: {
                int accountNumber = getIntegerInput("Enter account number to reset PIN: ");
                atm::model::User* user = findUser(accountNumber);
                if (user == nullptr || user->userType != atm::model::COMMON) {
                    std::cout << "Common user not found.\n";
                } else {
                    int newPin = getIntegerInput("Enter new PIN for the user: ");
                    user->pin = newPin;
                    saveData();
                    std::cout << "PIN reset successfully.\n";
                }
                break;
            }
            case 5:
                return;
            default:
                std::cout << "Invalid choice.\n";
        }
    }
}

void authenticate() {
    while (true) {
        std::cout << "\n--- ATM Login ---\n";
        int accountNumber = getIntegerInput("Account number: ");
        int pin = getIntegerInput("PIN: ");

        atm::model::User* currentUser = findUser(accountNumber);
        if (currentUser == nullptr || currentUser->pin != pin) {
            std::cout << "Login failed. Check account number and PIN.\n";
            continue;
        }

        std::cout << "\nWelcome, " << currentUser->name << "!\n";
        if (currentUser->userType == atm::model::ADMIN) {
            adminMenu();
        } else {
            commonMenu(*currentUser);
        }

        std::cout << "\nYou have been logged out.\n";
        break;
    }
}

void start() {
    initializeData();
    while (true) {
        std::cout << "\n=== ATM Workflow ===\n"
                  << "1. Login\n"
                  << "2. Exit\n"
                  << "Choose an option: ";

        int choice = getIntegerInput("");
        if (choice == 1) {
            authenticate();
        } else if (choice == 2) {
            std::cout << "Goodbye!\n";
            break;
        } else {
            std::cout << "Invalid choice.\n";
        }
    }
}

} // namespace atm::workflow
