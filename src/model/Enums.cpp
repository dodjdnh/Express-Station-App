#include "Enums.h"

namespace model {

std::string roleToString(Role role) {
    switch (role) {
        case Role::Admin:
            return "admin";
        case Role::Courier:
            return "courier";
        case Role::Student:
            return "student";
        default:
            return "unknown";
    }
}

Role stringToRole(const std::string& value) {
    if (value == "admin") {
        return Role::Admin;
    }
    if (value == "courier") {
        return Role::Courier;
    }
    if (value == "student") {
        return Role::Student;
    }
    return Role::Unknown;
}

std::string userStatusToString(UserStatus status) {
    switch (status) {
        case UserStatus::Active:
            return "active";
        case UserStatus::Disabled:
            return "disabled";
        default:
            return "unknown";
    }
}

UserStatus stringToUserStatus(const std::string& value) {
    if (value == "active") {
        return UserStatus::Active;
    }
    if (value == "disabled") {
        return UserStatus::Disabled;
    }
    return UserStatus::Unknown;
}

std::string packageStatusToString(PackageStatus status) {
    switch (status) {
        case PackageStatus::Stored:
            return "Stored";
        case PackageStatus::Notified:
            return "Notified";
        case PackageStatus::PickedUp:
            return "PickedUp";
        case PackageStatus::Lost:
            return "Lost";
        case PackageStatus::Returned:
            return "Returned";
        default:
            return "Unknown";
    }
}

PackageStatus stringToPackageStatus(const std::string& value) {
    if (value == "Stored") {
        return PackageStatus::Stored;
    }
    if (value == "Notified") {
        return PackageStatus::Notified;
    }
    if (value == "PickedUp") {
        return PackageStatus::PickedUp;
    }
    if (value == "Lost") {
        return PackageStatus::Lost;
    }
    if (value == "Returned") {
        return PackageStatus::Returned;
    }
    return PackageStatus::Unknown;
}

}  // namespace model
