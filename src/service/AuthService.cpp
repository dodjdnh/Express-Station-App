#include "AuthService.h"

#include <ctime>
#include <iomanip>
#include <sstream>
#include <vector>

#include "../model/Enums.h"

namespace {

const char* DEFAULT_ADMIN_USERNAME = "admin";
const char* DEFAULT_ADMIN_PASSWORD = "123456";
const char* DEFAULT_ADMIN_PHONE = "13800000000";

std::string currentTimestamp() {
    std::time_t now = std::time(NULL);
    std::tm* local = std::localtime(&now);
    if (local == NULL) {
        return "1970-01-01 00:00:00";
    }

    std::ostringstream output;
    output << std::put_time(local, "%Y-%m-%d %H:%M:%S");
    return output.str();
}

}  // namespace

namespace service {

AuthService::AuthService(storage::FileManager& fileManager) : fileManager_(fileManager) {
    ensureDefaultAdminExists();
}

AuthResult AuthService::login(const std::string& username, const std::string& password) const {
    std::vector<model::User> users = fileManager_.loadUsers();

    for (std::size_t i = 0; i < users.size(); ++i) {
        const model::User& user = users[i];
        if (user.getUsername() != username) {
            continue;
        }

        if (user.getPassword() != password) {
            appendLoginLog(username, false, "wrong_password");
            return AuthResult{false, "Password is incorrect.", model::User()};
        }

        if (!user.isActive()) {
            appendLoginLog(username, false, "disabled");
            return AuthResult{false, "User is disabled.", model::User()};
        }

        appendLoginLog(username, true, model::roleToString(user.getRole()));
        return AuthResult{true, "Login successful.", user};
    }

    appendLoginLog(username, false, "user_not_found");
    return AuthResult{false, "User not found.", model::User()};
}

void AuthService::ensureDefaultAdminExists() const {
    std::vector<model::User> users = fileManager_.loadUsers();
    if (!users.empty()) {
        return;
    }

    users.push_back(model::User(DEFAULT_ADMIN_USERNAME,
                                DEFAULT_ADMIN_PASSWORD,
                                model::Role::Admin,
                                model::UserStatus::Active,
                                DEFAULT_ADMIN_PHONE));
    fileManager_.saveUsers(users);
}

void AuthService::appendLoginLog(const std::string& username,
                                 bool success,
                                 const std::string& reason) const {
    std::ostringstream logLine;
    logLine << currentTimestamp()
            << '|'
            << username
            << '|'
            << "LOGIN"
            << '|'
            << (success ? "SUCCESS" : "FAILED")
            << '|'
            << reason;

    fileManager_.appendLog(logLine.str());
}

}  // namespace service
