#include "FileManager.h"

#include <fstream>
#include <sstream>
#include <stdexcept>
#include <vector>

namespace {

std::vector<std::string> splitByPipe(const std::string& line) {
    std::vector<std::string> parts;
    std::stringstream stream(line);
    std::string item;

    while (std::getline(stream, item, '|')) {
        parts.push_back(item);
    }

    return parts;
}

bool isBlankLine(const std::string& line) {
    for (char ch : line) {
        if (ch != ' ' && ch != '\t' && ch != '\r' && ch != '\n') {
            return false;
        }
    }
    return true;
}

}  // namespace

namespace storage {

FileManager::FileManager(const std::string& dataDirectory)
    : usersFilePath_(dataDirectory + "/users.txt"),
      packagesFilePath_(dataDirectory + "/packages.txt"),
      logsFilePath_(dataDirectory + "/logs.txt") {
    ensureDataFilesExist();
}

std::vector<model::User> FileManager::loadUsers() const {
    ensureDataFilesExist();

    std::vector<model::User> users;
    std::ifstream input(usersFilePath_);
    std::string line;

    while (std::getline(input, line)) {
        if (isBlankLine(line)) {
            continue;
        }

        std::vector<std::string> fields = splitByPipe(line);
        if (fields.size() != 5) {
            continue;
        }

        users.push_back(model::User(fields[0],
                                    fields[1],
                                    model::stringToRole(fields[2]),
                                    model::stringToUserStatus(fields[3]),
                                    fields[4]));
    }

    return users;
}

void FileManager::saveUsers(const std::vector<model::User>& users) const {
    ensureDataFilesExist();

    std::ofstream output(usersFilePath_, std::ios::trunc);
    if (!output.is_open()) {
        throw std::runtime_error("Failed to open users file for writing.");
    }

    for (std::size_t i = 0; i < users.size(); ++i) {
        const model::User& user = users[i];
        output << user.getUsername() << '|'
               << user.getPassword() << '|'
               << model::roleToString(user.getRole()) << '|'
               << model::userStatusToString(user.getStatus()) << '|'
               << user.getPhone();

        if (i + 1 < users.size()) {
            output << '\n';
        }
    }
}

std::vector<model::Package> FileManager::loadPackages() const {
    ensureDataFilesExist();

    std::vector<model::Package> packages;
    std::ifstream input(packagesFilePath_);
    std::string line;

    while (std::getline(input, line)) {
        if (isBlankLine(line)) {
            continue;
        }

        std::vector<std::string> fields = splitByPipe(line);
        if (fields.size() != 8) {
            continue;
        }

        packages.push_back(model::Package(fields[0],
                                          fields[1],
                                          fields[2],
                                          fields[3],
                                          fields[4],
                                          fields[5],
                                          model::stringToPackageStatus(fields[6]),
                                          fields[7]));
    }

    return packages;
}

void FileManager::savePackages(const std::vector<model::Package>& packages) const {
    ensureDataFilesExist();

    std::ofstream output(packagesFilePath_, std::ios::trunc);
    if (!output.is_open()) {
        throw std::runtime_error("Failed to open packages file for writing.");
    }

    for (std::size_t i = 0; i < packages.size(); ++i) {
        const model::Package& package = packages[i];
        output << package.getId() << '|'
               << package.getReceiverName() << '|'
               << package.getPhone() << '|'
               << package.getCompany() << '|'
               << package.getLocation() << '|'
               << package.getPickupCode() << '|'
               << model::packageStatusToString(package.getStatus()) << '|'
               << package.getArrivalTime();

        if (i + 1 < packages.size()) {
            output << '\n';
        }
    }
}

std::vector<std::string> FileManager::loadLogs() const {
    ensureDataFilesExist();

    std::vector<std::string> logs;
    std::ifstream input(logsFilePath_);
    std::string line;

    while (std::getline(input, line)) {
        if (isBlankLine(line)) {
            continue;
        }

        logs.push_back(line);
    }

    return logs;
}

void FileManager::appendLog(const std::string& logLine) const {
    ensureDataFilesExist();

    std::ofstream output(logsFilePath_, std::ios::app);
    if (!output.is_open()) {
        throw std::runtime_error("Failed to open logs file for appending.");
    }

    output << logLine << '\n';
}

void FileManager::ensureDataFilesExist() const {
    std::ofstream createUsers(usersFilePath_, std::ios::app);
    std::ofstream createPackages(packagesFilePath_, std::ios::app);
    std::ofstream createLogs(logsFilePath_, std::ios::app);
}

}  // namespace storage
