#ifndef EXPRESS_STATION_MODEL_USER_H
#define EXPRESS_STATION_MODEL_USER_H

#include <string>

#include "Enums.h"

namespace model {

class User {
public:
    User();
    User(const std::string& username,
         const std::string& password,
         Role role,
         UserStatus status,
         const std::string& phone);

    const std::string& getUsername() const;
    const std::string& getPassword() const;
    Role getRole() const;
    UserStatus getStatus() const;
    const std::string& getPhone() const;

    void setPassword(const std::string& password);
    void setRole(Role role);
    void setStatus(UserStatus status);
    void setPhone(const std::string& phone);

    bool isActive() const;

private:
    std::string username_;
    std::string password_;
    Role role_;
    UserStatus status_;
    std::string phone_;
};

}  // namespace model

#endif
