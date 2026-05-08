#include "Package.h"

namespace model {

Package::Package() : status_(PackageStatus::Unknown) {
}

Package::Package(const std::string& id,
                 const std::string& receiverName,
                 const std::string& phone,
                 const std::string& company,
                 const std::string& location,
                 const std::string& pickupCode,
                 PackageStatus status,
                 const std::string& arrivalTime)
    : id_(id),
      receiverName_(receiverName),
      phone_(phone),
      company_(company),
      location_(location),
      pickupCode_(pickupCode),
      status_(status),
      arrivalTime_(arrivalTime) {
}

const std::string& Package::getId() const {
    return id_;
}

const std::string& Package::getReceiverName() const {
    return receiverName_;
}

const std::string& Package::getPhone() const {
    return phone_;
}

const std::string& Package::getCompany() const {
    return company_;
}

const std::string& Package::getLocation() const {
    return location_;
}

const std::string& Package::getPickupCode() const {
    return pickupCode_;
}

PackageStatus Package::getStatus() const {
    return status_;
}

const std::string& Package::getArrivalTime() const {
    return arrivalTime_;
}

void Package::setReceiverName(const std::string& receiverName) {
    receiverName_ = receiverName;
}

void Package::setPhone(const std::string& phone) {
    phone_ = phone;
}

void Package::setCompany(const std::string& company) {
    company_ = company;
}

void Package::setLocation(const std::string& location) {
    location_ = location;
}

void Package::setPickupCode(const std::string& pickupCode) {
    pickupCode_ = pickupCode;
}

void Package::setStatus(PackageStatus status) {
    status_ = status;
}

void Package::setArrivalTime(const std::string& arrivalTime) {
    arrivalTime_ = arrivalTime;
}

bool Package::belongsToPhone(const std::string& phone) const {
    return phone_ == phone;
}

}  // namespace model
