#include "User.h"

namespace model {

User::User() : role_(Role::Unknown), status_(UserStatus::Unknown) {
}

User::User(const std::string& username,
           const std::string& password,
           Role role,
           UserStatus status,
           const std::string& phone)
    : username_(username),
      password_(password),
      role_(role),
      status_(status),
      phone_(phone) {
}

const std::string& User::getUsername() const {
    return username_;
}

const std::string& User::getPassword() const {
    return password_;
}

Role User::getRole() const {
    return role_;
}

UserStatus User::getStatus() const {
    return status_;
}

const std::string& User::getPhone() const {
    return phone_;
}

void User::setPassword(const std::string& password) {
    password_ = password;
}

void User::setRole(Role role) {
    role_ = role;
}

void User::setStatus(UserStatus status) {
    status_ = status;
}

void User::setPhone(const std::string& phone) {
    phone_ = phone;
}

bool User::isActive() const {
    return status_ == UserStatus::Active;
}

}  // namespace model
