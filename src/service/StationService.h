#ifndef EXPRESS_STATION_SERVICE_STATION_SERVICE_H
#define EXPRESS_STATION_SERVICE_STATION_SERVICE_H

#include <cstddef>
#include <string>
#include <vector>

#include "../model/Package.h"
#include "../storage/FileManager.h"

namespace service {

struct PackageResult {
    bool success;
    std::string message;
    model::Package package;
};

struct StationStatistics {
    std::size_t totalPackages;
    std::size_t storedCount;
    std::size_t notifiedCount;
    std::size_t pickedUpCount;
    std::size_t lostCount;
    std::size_t returnedCount;
    std::size_t pendingCount;
    std::size_t todayStoredCount;
    std::size_t exceptionCount;
};

class StationService {
public:
    explicit StationService(storage::FileManager& fileManager);

    PackageResult storePackage(const std::string& receiverName,
                               const std::string& phone,
                               const std::string& company,
                               const std::string& location,
                               const std::string& operatorName) const;

    PackageResult findPackageById(const std::string& id) const;
    std::vector<model::Package> findPackagesByPhone(const std::string& phone) const;
    std::vector<model::Package> findPackagesByReceiverName(const std::string& receiverName) const;
    std::vector<model::Package> findExceptionPackages() const;

    PackageResult updatePackageStatus(const std::string& id,
                                      model::PackageStatus targetStatus,
                                      const std::string& operatorName) const;

    PackageResult pickupPackage(const std::string& phone,
                                const std::string& pickupCode,
                                const std::string& operatorName) const;

    StationStatistics getStatistics() const;

private:
    storage::FileManager& fileManager_;

    void appendPackageLog(const std::string& operatorName,
                          const std::string& action,
                          bool success,
                          const std::string& detail) const;
};

}  // namespace service

#endif
