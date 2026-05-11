#include "StationService.h"

#include <ctime>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <vector>

#include "../model/Enums.h"

namespace {

std::tm currentLocalTime() {
    std::time_t now = std::time(NULL);
    std::tm* local = std::localtime(&now);
    if (local == NULL) {
        throw std::runtime_error("Failed to read current local time.");
    }

    return *local;
}

std::string currentTimestamp() {
    std::tm local = currentLocalTime();

    std::ostringstream output;
    output << std::put_time(&local, "%Y-%m-%d %H:%M:%S");
    return output.str();
}

std::string currentDateString() {
    std::tm local = currentLocalTime();

    std::ostringstream output;
    output << std::put_time(&local, "%Y-%m-%d");
    return output.str();
}

std::string normalizeOperatorName(const std::string& operatorName) {
    if (operatorName.empty()) {
        return "system";
    }
    return operatorName;
}

bool canTransit(model::PackageStatus from, model::PackageStatus to) {
    if (from == model::PackageStatus::Unknown || to == model::PackageStatus::Unknown) {
        return false;
    }

    if (from == to) {
        return false;
    }

    switch (from) {
        case model::PackageStatus::Stored:
            return to == model::PackageStatus::Notified ||
                   to == model::PackageStatus::PickedUp ||
                   to == model::PackageStatus::Lost ||
                   to == model::PackageStatus::Returned;
        case model::PackageStatus::Notified:
            return to == model::PackageStatus::PickedUp ||
                   to == model::PackageStatus::Lost ||
                   to == model::PackageStatus::Returned;
        default:
            return false;
    }
}

bool isInputEmpty(const std::string& value) {
    return value.empty();
}

bool packageIdExists(const std::vector<model::Package>& packages, const std::string& id) {
    for (std::size_t i = 0; i < packages.size(); ++i) {
        if (packages[i].getId() == id) {
            return true;
        }
    }
    return false;
}

bool pickupCodeExists(const std::vector<model::Package>& packages, const std::string& pickupCode) {
    for (std::size_t i = 0; i < packages.size(); ++i) {
        if (packages[i].getPickupCode() == pickupCode) {
            return true;
        }
    }
    return false;
}

std::string generatePackageId(const std::vector<model::Package>& packages) {
    std::tm local = currentLocalTime();

    std::ostringstream prefix;
    prefix << "PKG" << std::put_time(&local, "%Y%m%d%H%M%S");
    std::string timestampPrefix = prefix.str();

    for (int sequence = 1; sequence <= 999; ++sequence) {
        std::ostringstream candidate;
        candidate << timestampPrefix << std::setw(3) << std::setfill('0') << sequence;

        if (!packageIdExists(packages, candidate.str())) {
            return candidate.str();
        }
    }

    throw std::runtime_error("Failed to generate a unique package id.");
}

std::string generatePickupCode(const std::vector<model::Package>& packages) {
    long long baseCode = static_cast<long long>(std::time(NULL)) % 1000000;

    for (int offset = 0; offset < 1000000; ++offset) {
        int numericCode = static_cast<int>((baseCode + offset) % 1000000);
        std::ostringstream candidate;
        candidate << std::setw(6) << std::setfill('0') << numericCode;

        if (!pickupCodeExists(packages, candidate.str())) {
            return candidate.str();
        }
    }

    throw std::runtime_error("Failed to generate a unique pickup code.");
}

}  // namespace

namespace service {

StationService::StationService(storage::FileManager& fileManager) : fileManager_(fileManager) {
}

PackageResult StationService::storePackage(const std::string& receiverName,
                                           const std::string& phone,
                                           const std::string& company,
                                           const std::string& location,
                                           const std::string& operatorName) const {
    if (isInputEmpty(receiverName) || isInputEmpty(phone) ||
        isInputEmpty(company) || isInputEmpty(location)) {
        appendPackageLog(operatorName, "STORE_PACKAGE", false, "empty_required_field");
        return PackageResult{false, "Required fields cannot be empty.", model::Package()};
    }

    std::vector<model::Package> packages = fileManager_.loadPackages();
    std::string id = generatePackageId(packages);
    std::string pickupCode = generatePickupCode(packages);

    model::Package package(id,
                           receiverName,
                           phone,
                           company,
                           location,
                           pickupCode,
                           model::PackageStatus::Stored,
                           currentTimestamp());

    packages.push_back(package);
    fileManager_.savePackages(packages);
    appendPackageLog(operatorName, "STORE_PACKAGE", true, id + ":" + pickupCode);

    return PackageResult{true, "Package stored successfully.", package};
}

PackageResult StationService::findPackageById(const std::string& id) const {
    if (isInputEmpty(id)) {
        return PackageResult{false, "Package id cannot be empty.", model::Package()};
    }

    std::vector<model::Package> packages = fileManager_.loadPackages();
    for (std::size_t i = 0; i < packages.size(); ++i) {
        const model::Package& package = packages[i];
        if (package.getId() == id) {
            return PackageResult{true, "Package found.", package};
        }
    }

    return PackageResult{false, "Package not found.", model::Package()};
}

std::vector<model::Package> StationService::findPackagesByPhone(const std::string& phone) const {
    std::vector<model::Package> matches;
    if (isInputEmpty(phone)) {
        return matches;
    }

    std::vector<model::Package> packages = fileManager_.loadPackages();
    for (std::size_t i = 0; i < packages.size(); ++i) {
        const model::Package& package = packages[i];
        if (package.belongsToPhone(phone)) {
            matches.push_back(package);
        }
    }

    return matches;
}

std::vector<model::Package> StationService::findPackagesByReceiverName(const std::string& receiverName) const {
    std::vector<model::Package> matches;
    if (isInputEmpty(receiverName)) {
        return matches;
    }

    std::vector<model::Package> packages = fileManager_.loadPackages();
    for (std::size_t i = 0; i < packages.size(); ++i) {
        const model::Package& package = packages[i];
        if (package.getReceiverName() == receiverName) {
            matches.push_back(package);
        }
    }

    return matches;
}

std::vector<model::Package> StationService::findExceptionPackages() const {
    std::vector<model::Package> matches;
    std::vector<model::Package> packages = fileManager_.loadPackages();

    for (std::size_t i = 0; i < packages.size(); ++i) {
        const model::Package& package = packages[i];
        if (package.getStatus() == model::PackageStatus::Lost ||
            package.getStatus() == model::PackageStatus::Returned) {
            matches.push_back(package);
        }
    }

    return matches;
}

PackageResult StationService::updatePackageStatus(const std::string& id,
                                                  model::PackageStatus targetStatus,
                                                  const std::string& operatorName) const {
    if (isInputEmpty(id)) {
        appendPackageLog(operatorName, "UPDATE_STATUS", false, "empty_id");
        return PackageResult{false, "Package id cannot be empty.", model::Package()};
    }

    std::vector<model::Package> packages = fileManager_.loadPackages();
    for (std::size_t i = 0; i < packages.size(); ++i) {
        model::Package& package = packages[i];
        if (package.getId() != id) {
            continue;
        }

        model::PackageStatus currentStatus = package.getStatus();
        if (!canTransit(currentStatus, targetStatus)) {
            appendPackageLog(operatorName,
                             "UPDATE_STATUS",
                             false,
                             id + ":" + model::packageStatusToString(currentStatus) + "->" +
                                 model::packageStatusToString(targetStatus));
            return PackageResult{false, "Package status transition is not allowed.", model::Package()};
        }

        package.setStatus(targetStatus);
        fileManager_.savePackages(packages);
        appendPackageLog(operatorName,
                         "UPDATE_STATUS",
                         true,
                         id + ":" + model::packageStatusToString(currentStatus) + "->" +
                             model::packageStatusToString(targetStatus));

        return PackageResult{true, "Package status updated successfully.", package};
    }

    appendPackageLog(operatorName, "UPDATE_STATUS", false, "not_found:" + id);
    return PackageResult{false, "Package not found.", model::Package()};
}

PackageResult StationService::pickupPackage(const std::string& phone,
                                            const std::string& pickupCode,
                                            const std::string& operatorName) const {
    if (isInputEmpty(phone) || isInputEmpty(pickupCode)) {
        appendPackageLog(operatorName, "PICKUP_PACKAGE", false, "empty_phone_or_pickup_code");
        return PackageResult{false, "Phone and pickup code cannot be empty.", model::Package()};
    }

    std::vector<model::Package> packages = fileManager_.loadPackages();
    for (std::size_t i = 0; i < packages.size(); ++i) {
        model::Package& package = packages[i];
        if (!package.belongsToPhone(phone) || package.getPickupCode() != pickupCode) {
            continue;
        }

        model::PackageStatus currentStatus = package.getStatus();
        if (!canTransit(currentStatus, model::PackageStatus::PickedUp)) {
            appendPackageLog(operatorName,
                             "PICKUP_PACKAGE",
                             false,
                             package.getId() + ":" + model::packageStatusToString(currentStatus));
            return PackageResult{false, "Package cannot be picked up in current status.", model::Package()};
        }

        package.setStatus(model::PackageStatus::PickedUp);
        fileManager_.savePackages(packages);
        appendPackageLog(operatorName, "PICKUP_PACKAGE", true, package.getId());

        return PackageResult{true, "Package picked up successfully.", package};
    }

    appendPackageLog(operatorName, "PICKUP_PACKAGE", false, "not_found:" + phone + ":" + pickupCode);
    return PackageResult{false, "Package not found for the given phone and pickup code.", model::Package()};
}

StationStatistics StationService::getStatistics() const {
    StationStatistics statistics = {0, 0, 0, 0, 0, 0, 0, 0, 0};
    std::vector<model::Package> packages = fileManager_.loadPackages();
    std::string currentDate = currentDateString();

    statistics.totalPackages = packages.size();

    for (std::size_t i = 0; i < packages.size(); ++i) {
        const model::Package& package = packages[i];
        if (package.getArrivalTime().size() >= 10 &&
            package.getArrivalTime().substr(0, 10) == currentDate) {
            ++statistics.todayStoredCount;
        }

        switch (package.getStatus()) {
            case model::PackageStatus::Stored:
                ++statistics.storedCount;
                ++statistics.pendingCount;
                break;
            case model::PackageStatus::Notified:
                ++statistics.notifiedCount;
                ++statistics.pendingCount;
                break;
            case model::PackageStatus::PickedUp:
                ++statistics.pickedUpCount;
                break;
            case model::PackageStatus::Lost:
                ++statistics.lostCount;
                ++statistics.exceptionCount;
                break;
            case model::PackageStatus::Returned:
                ++statistics.returnedCount;
                ++statistics.exceptionCount;
                break;
            default:
                break;
        }
    }

    return statistics;
}

void StationService::appendPackageLog(const std::string& operatorName,
                                      const std::string& action,
                                      bool success,
                                      const std::string& detail) const {
    std::ostringstream logLine;
    logLine << currentTimestamp()
            << '|'
            << normalizeOperatorName(operatorName)
            << '|'
            << action
            << '|'
            << (success ? "SUCCESS" : "FAILED")
            << '|'
            << detail;

    fileManager_.appendLog(logLine.str());
}

}  // namespace service
