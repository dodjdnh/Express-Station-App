#ifndef EXPRESS_STATION_UI_MENU_H
#define EXPRESS_STATION_UI_MENU_H

#include <string>
#include <vector>

#include "../model/Package.h"
#include "../model/User.h"
#include "../service/AuthService.h"
#include "../service/StationService.h"
#include "../storage/FileManager.h"

namespace ui {

class Menu {
public:
    Menu(storage::FileManager& fileManager,
         service::AuthService& authService,
         service::StationService& stationService);

    int run();

private:
    storage::FileManager& fileManager_;
    service::AuthService& authService_;
    service::StationService& stationService_;

    void clearScreen() const;
    void waitForEnter() const;
    void showScreenHeader(const std::string& title, const std::string& subtitle) const;
    void showRoleHeader(const std::string& title, const model::User& user) const;
    void showInfoMessage(const std::string& message) const;
    void showSuccessMessage(const std::string& message) const;
    void showWarningMessage(const std::string& message) const;
    void showErrorMessage(const std::string& message) const;
    void showPrompt(const std::string& prompt) const;
    std::string readLine(const std::string& prompt) const;

    service::AuthResult runLoginFlow() const;
    void runRoleMenu(const model::User& user);
    void runAdminMenu(const model::User& user);
    void runCourierMenu(const model::User& user);
    void runStudentMenu(const model::User& user);

    void handleStorePackage(const model::User& user);
    void handleQueryById();
    void handleQueryByPhone(const std::string& defaultPhone);
    void handleQueryByReceiverName();
    void handleUpdateStatus(const model::User& user);
    void handlePickup(const std::string& defaultPhone, const model::User& user);
    void handleViewLogs(const model::User& user);
    void handleExceptionPackages(const model::User& user);

    model::PackageStatus readStatusChoice() const;
    model::PackageStatus readExceptionStatusChoice() const;
    void renderPackageDetail(const model::Package& package) const;
    void renderPackageTable(const std::vector<model::Package>& packages) const;
    void renderLogTable(const std::vector<std::string>& logs) const;
    void renderStatistics(const service::StationStatistics& statistics) const;
};

}  // namespace ui

#endif
