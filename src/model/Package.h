#ifndef EXPRESS_STATION_MODEL_PACKAGE_H
#define EXPRESS_STATION_MODEL_PACKAGE_H

#include <string>

#include "Enums.h"

namespace model {

class Package {
public:
    Package();
    Package(const std::string& id,
            const std::string& receiverName,
            const std::string& phone,
            const std::string& company,
            const std::string& location,
            const std::string& pickupCode,
            PackageStatus status,
            const std::string& arrivalTime);

    const std::string& getId() const;
    const std::string& getReceiverName() const;
    const std::string& getPhone() const;
    const std::string& getCompany() const;
    const std::string& getLocation() const;
    const std::string& getPickupCode() const;
    PackageStatus getStatus() const;
    const std::string& getArrivalTime() const;

    void setReceiverName(const std::string& receiverName);
    void setPhone(const std::string& phone);
    void setCompany(const std::string& company);
    void setLocation(const std::string& location);
    void setPickupCode(const std::string& pickupCode);
    void setStatus(PackageStatus status);
    void setArrivalTime(const std::string& arrivalTime);

    bool belongsToPhone(const std::string& phone) const;

private:
    std::string id_;
    std::string receiverName_;
    std::string phone_;
    std::string company_;
    std::string location_;
    std::string pickupCode_;
    PackageStatus status_;
    std::string arrivalTime_;
};

}  // namespace model

#endif
