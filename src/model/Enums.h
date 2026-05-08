#ifndef EXPRESS_STATION_MODEL_ENUMS_H
#define EXPRESS_STATION_MODEL_ENUMS_H

#include <string>

namespace model {

enum class Role {
    Admin,
    Courier,
    Student,
    Unknown
};

enum class UserStatus {
    Active,
    Disabled,
    Unknown
};

enum class PackageStatus {
    Stored,
    Notified,
    PickedUp,
    Lost,
    Returned,
    Unknown
};

std::string roleToString(Role role);
Role stringToRole(const std::string& value);

std::string userStatusToString(UserStatus status);
UserStatus stringToUserStatus(const std::string& value);

std::string packageStatusToString(PackageStatus status);
PackageStatus stringToPackageStatus(const std::string& value);

}  // namespace model

#endif
