#ifndef EXPRESS_STATION_STORAGE_FILE_MANAGER_H
#define EXPRESS_STATION_STORAGE_FILE_MANAGER_H

#include <string>
#include <vector>

#include "../model/Package.h"
#include "../model/User.h"

namespace storage {

class FileManager {
public:
    explicit FileManager(const std::string& dataDirectory = "data");

    std::vector<model::User> loadUsers() const;
    void saveUsers(const std::vector<model::User>& users) const;
    std::vector<model::Package> loadPackages() const;
    void savePackages(const std::vector<model::Package>& packages) const;
    std::vector<std::string> loadLogs() const;
    void appendLog(const std::string& logLine) const;

private:
    std::string usersFilePath_;
    std::string packagesFilePath_;
    std::string logsFilePath_;

    void ensureDataFilesExist() const;
};

}  // namespace storage

#endif
