#ifndef EXPRESS_STATION_SERVICE_AUTH_SERVICE_H
#define EXPRESS_STATION_SERVICE_AUTH_SERVICE_H

#include <string>

#include "../model/User.h"
#include "../storage/FileManager.h"

namespace service {

struct AuthResult {
    bool success;
    std::string message;
    model::User user;
};

class AuthService {
public:
    explicit AuthService(storage::FileManager& fileManager);

    AuthResult login(const std::string& username, const std::string& password) const;

private:
    storage::FileManager& fileManager_;

    void ensureDefaultAdminExists() const;
    void appendLoginLog(const std::string& username, bool success, const std::string& reason) const;
};

}  // namespace service

#endif
