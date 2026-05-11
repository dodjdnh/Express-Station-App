#include "Menu.h"

#include <algorithm>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

#include "../model/Enums.h"

namespace {

const char* COLOR_RESET = "\033[0m";
const char* COLOR_TITLE = "\033[1;36m";
const char* COLOR_INFO = "\033[1;34m";
const char* COLOR_SUCCESS = "\033[1;32m";
const char* COLOR_WARNING = "\033[1;33m";
const char* COLOR_ERROR = "\033[1;31m";
const char* COLOR_MUTED = "\033[0;37m";
const std::size_t LOGS_PAGE_SIZE = 8;

std::string roleLabel(model::Role role) {
    switch (role) {
        case model::Role::Admin:
            return "admin";
        case model::Role::Courier:
            return "courier";
        case model::Role::Student:
            return "student";
        default:
            return "unknown";
    }
}

std::string padOrTrim(const std::string& value, std::size_t width) {
    if (value.size() <= width) {
        return value;
    }

    if (width <= 3) {
        return value.substr(0, width);
    }

    return value.substr(0, width - 3) + "...";
}

std::vector<std::string> splitByPipe(const std::string& line) {
    std::vector<std::string> parts;
    std::string current;

    for (std::size_t i = 0; i < line.size(); ++i) {
        if (line[i] == '|') {
            parts.push_back(current);
            current.clear();
            continue;
        }

        current += line[i];
    }

    parts.push_back(current);
    return parts;
}

}  // namespace

namespace ui {

Menu::Menu(storage::FileManager& fileManager,
           service::AuthService& authService,
           service::StationService& stationService)
    : fileManager_(fileManager),
      authService_(authService),
      stationService_(stationService) {
}

int Menu::run() {
    service::AuthResult result = runLoginFlow();
    if (!result.success) {
        showErrorMessage(result.message);
        waitForEnter();
        return 1;
    }

    showSuccessMessage(result.message);
    waitForEnter();
    runRoleMenu(result.user);
    showScreenHeader("Session Ended", "You have logged out of Express Station App.");
    showInfoMessage("Session ended.");
    waitForEnter();
    return 0;
}

void Menu::clearScreen() const {
    std::cout << "\033[2J\033[H";
}

void Menu::waitForEnter() const {
    std::cout << std::endl;
    showPrompt("Press Enter to continue...");

    std::string ignored;
    std::getline(std::cin, ignored);
}

void Menu::showScreenHeader(const std::string& title, const std::string& subtitle) const {
    clearScreen();
    std::cout << COLOR_TITLE
              << "============================================================" << '\n'
              << "  [PKG] Express Station App" << '\n'
              << "============================================================"
              << COLOR_RESET << '\n'
              << COLOR_INFO << "  " << title << COLOR_RESET << '\n';
    if (!subtitle.empty()) {
        std::cout << COLOR_MUTED << "  " << subtitle << COLOR_RESET << '\n';
    }
    std::cout << std::endl;
}

void Menu::showRoleHeader(const std::string& title, const model::User& user) const {
    showScreenHeader(title,
                     "current user: " + user.getUsername() + " | role: " + roleLabel(user.getRole()));
}

void Menu::showInfoMessage(const std::string& message) const {
    std::cout << COLOR_INFO << "[USR] " << message << COLOR_RESET << std::endl;
}

void Menu::showSuccessMessage(const std::string& message) const {
    std::cout << COLOR_SUCCESS << "[OK] " << message << COLOR_RESET << std::endl;
}

void Menu::showWarningMessage(const std::string& message) const {
    std::cout << COLOR_WARNING << "[WARN] " << message << COLOR_RESET << std::endl;
}

void Menu::showErrorMessage(const std::string& message) const {
    std::cout << COLOR_ERROR << "[ERR] " << message << COLOR_RESET << std::endl;
}

void Menu::showPrompt(const std::string& prompt) const {
    std::cout << COLOR_MUTED << prompt << COLOR_RESET;
}

std::string Menu::readLine(const std::string& prompt) const {
    std::string value;
    showPrompt(prompt);
    std::getline(std::cin, value);
    return value;
}

service::AuthResult Menu::runLoginFlow() const {
    showScreenHeader("Login", "Enter username and password to continue.");
    std::string username = readLine("Username: ");
    std::string password = readLine("Password: ");
    return authService_.login(username, password);
}

void Menu::runRoleMenu(const model::User& user) {
    switch (user.getRole()) {
        case model::Role::Admin:
            runAdminMenu(user);
            return;
        case model::Role::Courier:
            runCourierMenu(user);
            return;
        case model::Role::Student:
            runStudentMenu(user);
            return;
        default:
            showErrorMessage("Unknown role.");
            return;
    }
}

void Menu::runAdminMenu(const model::User& user) {
    while (true) {
        showRoleHeader("Admin Menu", user);
        std::cout << "  1. Store package" << '\n'
                  << "  2. Query package by id" << '\n'
                  << "  3. Query packages by phone" << '\n'
                  << "  4. Query packages by receiver name" << '\n'
                  << "  5. Update package status" << '\n'
                  << "  6. Pickup package" << '\n'
                  << "  7. View statistics" << '\n'
                  << "  8. View recent logs" << '\n'
                  << "  9. Handle exception packages" << '\n'
                  << "  0. Exit" << '\n'
                  << std::endl;

        std::string choice = readLine("Select: ");
        if (choice == "0") {
            return;
        }
        if (choice == "1") {
            handleStorePackage(user);
        } else if (choice == "2") {
            handleQueryById();
        } else if (choice == "3") {
            handleQueryByPhone("");
        } else if (choice == "4") {
            handleQueryByReceiverName();
        } else if (choice == "5") {
            handleUpdateStatus(user);
        } else if (choice == "6") {
            handlePickup("", user);
        } else if (choice == "7") {
            renderStatistics(stationService_.getStatistics());
            waitForEnter();
        } else if (choice == "8") {
            handleViewLogs(user);
        } else if (choice == "9") {
            handleExceptionPackages(user);
        } else {
            showWarningMessage("Invalid menu choice.");
            waitForEnter();
        }
    }
}

void Menu::runCourierMenu(const model::User& user) {
    while (true) {
        showRoleHeader("Courier Menu", user);
        std::cout << "  1. Store package" << '\n'
                  << "  2. Query package by id" << '\n'
                  << "  3. Query packages by phone" << '\n'
                  << "  4. Update package status" << '\n'
                  << "  5. Pickup package" << '\n'
                  << "  0. Exit" << '\n'
                  << std::endl;

        std::string choice = readLine("Select: ");
        if (choice == "0") {
            return;
        }
        if (choice == "1") {
            handleStorePackage(user);
        } else if (choice == "2") {
            handleQueryById();
        } else if (choice == "3") {
            handleQueryByPhone("");
        } else if (choice == "4") {
            handleUpdateStatus(user);
        } else if (choice == "5") {
            handlePickup("", user);
        } else {
            showWarningMessage("Invalid menu choice.");
            waitForEnter();
        }
    }
}

void Menu::runStudentMenu(const model::User& user) {
    while (true) {
        showRoleHeader("Student Menu", user);
        std::cout << "  1. Query my packages" << '\n'
                  << "  2. Pickup package" << '\n'
                  << "  0. Exit" << '\n'
                  << std::endl;

        std::string choice = readLine("Select: ");
        if (choice == "0") {
            return;
        }
        if (choice == "1") {
            handleQueryByPhone(user.getPhone());
        } else if (choice == "2") {
            handlePickup(user.getPhone(), user);
        } else {
            showWarningMessage("Invalid menu choice.");
            waitForEnter();
        }
    }
}

void Menu::handleStorePackage(const model::User& user) {
    showRoleHeader("Store Package", user);
    showInfoMessage("Fill package receiver information.");
    std::string receiverName = readLine("Receiver name: ");
    std::string phone = readLine("Phone: ");
    std::string company = readLine("Company: ");
    std::string location = readLine("Location: ");

    service::PackageResult result =
        stationService_.storePackage(receiverName, phone, company, location, user.getUsername());
    showRoleHeader("Store Package Result", user);
    if (!result.success) {
        showErrorMessage(result.message);
        waitForEnter();
        return;
    }

    showSuccessMessage(result.message);
    showInfoMessage("System generated package id and pickup code.");
    renderPackageDetail(result.package);
    waitForEnter();
}

void Menu::handleQueryById() {
    showScreenHeader("Query Package By Id", "search a single package");
    std::string id = readLine("Package id: ");
    service::PackageResult result = stationService_.findPackageById(id);
    showScreenHeader("Query Package Result", "single package search result");
    if (!result.success) {
        showWarningMessage(result.message);
        waitForEnter();
        return;
    }

    showSuccessMessage(result.message);
    renderPackageDetail(result.package);
    waitForEnter();
}

void Menu::handleQueryByPhone(const std::string& defaultPhone) {
    showScreenHeader("Query Packages By Phone", "search all packages under one phone");
    std::string phone = defaultPhone;
    if (phone.empty()) {
        phone = readLine("Phone: ");
    } else {
        showInfoMessage("Using current phone: " + phone);
    }

    std::vector<model::Package> packages = stationService_.findPackagesByPhone(phone);
    showScreenHeader("Query Packages Result", "packages matched by phone");
    showInfoMessage("Phone: " + phone);
    renderPackageTable(packages);
    waitForEnter();
}

void Menu::handleQueryByReceiverName() {
    showScreenHeader("Query Packages By Receiver", "search all packages under one receiver name");
    std::string receiverName = readLine("Receiver name: ");
    std::vector<model::Package> packages = stationService_.findPackagesByReceiverName(receiverName);
    showScreenHeader("Query Packages Result", "packages matched by receiver name");
    showInfoMessage("Receiver: " + receiverName);
    renderPackageTable(packages);
    waitForEnter();
}

void Menu::handleUpdateStatus(const model::User& user) {
    showRoleHeader("Update Package Status", user);
    showInfoMessage("Advance package through valid transitions.");
    std::string id = readLine("Package id: ");
    model::PackageStatus targetStatus = readStatusChoice();
    if (targetStatus == model::PackageStatus::Unknown) {
        showRoleHeader("Update Package Status", user);
        showWarningMessage("Invalid status choice.");
        waitForEnter();
        return;
    }

    service::PackageResult result =
        stationService_.updatePackageStatus(id, targetStatus, user.getUsername());
    showRoleHeader("Update Status Result", user);
    if (!result.success) {
        showErrorMessage(result.message);
        waitForEnter();
        return;
    }

    showSuccessMessage(result.message);
    renderPackageDetail(result.package);
    waitForEnter();
}

void Menu::handlePickup(const std::string& defaultPhone, const model::User& user) {
    showRoleHeader("Pickup Package", user);
    showInfoMessage("Verify phone and pickup code.");
    std::string phone = defaultPhone;
    if (phone.empty()) {
        phone = readLine("Phone: ");
    } else {
        showInfoMessage("Using current phone: " + phone);
    }

    std::string pickupCode = readLine("Pickup code: ");
    service::PackageResult result =
        stationService_.pickupPackage(phone, pickupCode, user.getUsername());
    showRoleHeader("Pickup Result", user);
    if (!result.success) {
        showErrorMessage(result.message);
        waitForEnter();
        return;
    }

    showSuccessMessage(result.message);
    renderPackageDetail(result.package);
    waitForEnter();
}

void Menu::handleViewLogs(const model::User& user) {
    std::vector<std::string> logs = fileManager_.loadLogs();
    if (logs.empty()) {
        showRoleHeader("Recent Logs", user);
        showWarningMessage("No logs found.");
        waitForEnter();
        return;
    }

    std::vector<std::string> recentLogs;
    std::size_t start = logs.size() > 20 ? logs.size() - 20 : 0;
    for (std::size_t i = logs.size(); i > start; --i) {
        recentLogs.push_back(logs[i - 1]);
    }

    std::size_t pageCount =
        (recentLogs.size() + LOGS_PAGE_SIZE - 1) / LOGS_PAGE_SIZE;

    for (std::size_t pageIndex = 0; pageIndex < pageCount; ++pageIndex) {
        std::size_t pageStart = pageIndex * LOGS_PAGE_SIZE;
        std::size_t pageEnd = std::min(pageStart + LOGS_PAGE_SIZE, recentLogs.size());
        std::vector<std::string> pageLogs;
        for (std::size_t i = pageStart; i < pageEnd; ++i) {
            pageLogs.push_back(recentLogs[i]);
        }

        showRoleHeader("Recent Logs", user);
        showInfoMessage("Showing latest " + std::to_string(recentLogs.size()) +
                        " records. Page " + std::to_string(pageIndex + 1) +
                        "/" + std::to_string(pageCount) + ".");
        renderLogTable(pageLogs);

        if (pageIndex + 1 < pageCount) {
            std::string action = readLine("Press Enter for next page, or input q to return: ");
            if (action == "q" || action == "Q") {
                return;
            }
        } else {
            waitForEnter();
        }
    }
}

void Menu::handleExceptionPackages(const model::User& user) {
    showRoleHeader("Exception Packages", user);
    std::vector<model::Package> exceptionPackages = stationService_.findExceptionPackages();
    if (exceptionPackages.empty()) {
        showWarningMessage("No exception packages found.");
    } else {
        showInfoMessage("Current exception package list.");
        renderPackageTable(exceptionPackages);
    }

    showInfoMessage("You can mark a package as Lost or Returned here.");
    std::string id = readLine("Package id (leave empty to return): ");
    if (id.empty()) {
        return;
    }

    model::PackageStatus targetStatus = readExceptionStatusChoice();
    if (targetStatus == model::PackageStatus::Unknown) {
        showRoleHeader("Exception Packages", user);
        showWarningMessage("Invalid exception status choice.");
        waitForEnter();
        return;
    }

    service::PackageResult result =
        stationService_.updatePackageStatus(id, targetStatus, user.getUsername());
    showRoleHeader("Exception Result", user);
    if (!result.success) {
        showErrorMessage(result.message);
        waitForEnter();
        return;
    }

    showSuccessMessage(result.message);
    renderPackageDetail(result.package);
    waitForEnter();
}

model::PackageStatus Menu::readStatusChoice() const {
    std::cout << COLOR_MUTED
              << "Status choices: 1.Notified 2.PickedUp 3.Lost 4.Returned"
              << COLOR_RESET << std::endl;
    std::string choice = readLine("Status: ");

    if (choice == "1") {
        return model::PackageStatus::Notified;
    }
    if (choice == "2") {
        return model::PackageStatus::PickedUp;
    }
    if (choice == "3") {
        return model::PackageStatus::Lost;
    }
    if (choice == "4") {
        return model::PackageStatus::Returned;
    }

    return model::PackageStatus::Unknown;
}

model::PackageStatus Menu::readExceptionStatusChoice() const {
    std::cout << COLOR_MUTED
              << "Exception choices: 1.Lost 2.Returned"
              << COLOR_RESET << std::endl;
    std::string choice = readLine("Status: ");

    if (choice == "1") {
        return model::PackageStatus::Lost;
    }
    if (choice == "2") {
        return model::PackageStatus::Returned;
    }

    return model::PackageStatus::Unknown;
}

void Menu::renderPackageDetail(const model::Package& package) const {
    std::cout << COLOR_TITLE
              << "------------------------------------------------------------"
              << COLOR_RESET << '\n'
              << std::left
              << std::setw(16) << "Id" << ": " << package.getId() << '\n'
              << std::setw(16) << "Receiver" << ": " << package.getReceiverName() << '\n'
              << std::setw(16) << "Phone" << ": " << package.getPhone() << '\n'
              << std::setw(16) << "Company" << ": " << package.getCompany() << '\n'
              << std::setw(16) << "Location" << ": " << package.getLocation() << '\n'
              << std::setw(16) << "Pickup Code" << ": " << package.getPickupCode() << '\n'
              << std::setw(16) << "Status" << ": " << model::packageStatusToString(package.getStatus()) << '\n'
              << std::setw(16) << "Arrival Time" << ": " << package.getArrivalTime() << '\n'
              << COLOR_TITLE
              << "------------------------------------------------------------"
              << COLOR_RESET << std::endl;
}

void Menu::renderPackageTable(const std::vector<model::Package>& packages) const {
    if (packages.empty()) {
        showWarningMessage("No packages found.");
        return;
    }

    std::cout << COLOR_TITLE
              << "-------------------------------------------------------------------------------"
              << COLOR_RESET << '\n'
              << std::left
              << std::setw(21) << "Id"
              << std::setw(12) << "Receiver"
              << std::setw(14) << "Phone"
              << std::setw(10) << "Company"
              << std::setw(10) << "Status"
              << std::setw(10) << "Pickup"
              << '\n'
              << COLOR_TITLE
              << "-------------------------------------------------------------------------------"
              << COLOR_RESET << std::endl;

    for (std::size_t i = 0; i < packages.size(); ++i) {
        const model::Package& package = packages[i];
        std::cout << std::left
                  << std::setw(21) << padOrTrim(package.getId(), 20)
                  << std::setw(12) << padOrTrim(package.getReceiverName(), 11)
                  << std::setw(14) << padOrTrim(package.getPhone(), 13)
                  << std::setw(10) << padOrTrim(package.getCompany(), 9)
                  << std::setw(10) << padOrTrim(model::packageStatusToString(package.getStatus()), 9)
                  << std::setw(10) << padOrTrim(package.getPickupCode(), 9)
                  << std::endl;
    }

    std::cout << COLOR_TITLE
              << "-------------------------------------------------------------------------------"
              << COLOR_RESET << std::endl;
}

void Menu::renderLogTable(const std::vector<std::string>& logs) const {
    std::cout << COLOR_TITLE
              << "------------------------------------------------------------------------------------------"
              << COLOR_RESET << '\n'
              << std::left
              << std::setw(21) << "Time"
              << std::setw(14) << "Operator"
              << std::setw(18) << "Action"
              << std::setw(10) << "Result"
              << std::setw(28) << "Detail"
              << '\n'
              << COLOR_TITLE
              << "------------------------------------------------------------------------------------------"
              << COLOR_RESET << std::endl;

    for (std::size_t i = 0; i < logs.size(); ++i) {
        std::vector<std::string> fields = splitByPipe(logs[i]);
        if (fields.size() < 5) {
            std::cout << std::setw(21) << "-"
                      << std::setw(14) << "-"
                      << std::setw(18) << "RAW"
                      << std::setw(10) << "-"
                      << std::setw(28) << padOrTrim(logs[i], 27)
                      << std::endl;
            continue;
        }

        std::cout << std::left
                  << std::setw(21) << padOrTrim(fields[0], 20)
                  << std::setw(14) << padOrTrim(fields[1], 13)
                  << std::setw(18) << padOrTrim(fields[2], 17)
                  << std::setw(10) << padOrTrim(fields[3], 9)
                  << std::setw(28) << padOrTrim(fields[4], 27)
                  << std::endl;
    }

    std::cout << COLOR_TITLE
              << "------------------------------------------------------------------------------------------"
              << COLOR_RESET << std::endl;
}

void Menu::renderStatistics(const service::StationStatistics& statistics) const {
    showScreenHeader("Station Statistics", "package overview");
    std::cout << COLOR_TITLE
              << "------------------------------------------------------------"
              << COLOR_RESET << '\n'
              << std::left
              << std::setw(18) << "Total Packages" << ": " << statistics.totalPackages << '\n'
              << std::setw(18) << "Stored" << ": " << statistics.storedCount << '\n'
              << std::setw(18) << "Notified" << ": " << statistics.notifiedCount << '\n'
              << std::setw(18) << "PickedUp" << ": " << statistics.pickedUpCount << '\n'
              << std::setw(18) << "Lost" << ": " << statistics.lostCount << '\n'
              << std::setw(18) << "Returned" << ": " << statistics.returnedCount << '\n'
              << std::setw(18) << "Pending" << ": " << statistics.pendingCount << '\n'
              << std::setw(18) << "Today Stored" << ": " << statistics.todayStoredCount << '\n'
              << std::setw(18) << "Exception Count" << ": " << statistics.exceptionCount << '\n'
              << COLOR_TITLE
              << "------------------------------------------------------------"
              << COLOR_RESET << std::endl;
}

}  // namespace ui
