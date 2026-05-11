#include <iostream>
#include <stdexcept>

#include "service/AuthService.h"
#include "service/StationService.h"
#include "storage/FileManager.h"
#include "ui/Menu.h"

int main() {
    try {
        storage::FileManager fileManager;
        service::AuthService authService(fileManager);
        service::StationService stationService(fileManager);
        ui::Menu menu(fileManager, authService, stationService);

        return menu.run();
    } catch (const std::exception& ex) {
        std::cerr << "Application error: " << ex.what() << std::endl;
        return 1;
    }
}
