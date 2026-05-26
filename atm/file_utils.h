#ifndef ATM_FILE_UTILS_H
#define ATM_FILE_UTILS_H

#include <string>
#include <vector>
#include "user.h"

namespace atm::storage {
    bool loadUsers(std::vector<atm::model::User>& users, const std::string& filename);
    bool saveUsers(const std::vector<atm::model::User>& users, const std::string& filename);
}

#endif // ATM_FILE_UTILS_H
