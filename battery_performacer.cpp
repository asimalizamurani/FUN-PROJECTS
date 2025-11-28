#include <windows.h>
#include <iostream>
#include <string>
#include <thread>
#include <chrono>

class BatteryStatus {
public:
    static int getBatteryPercentage() {
        SYSTEM_POWER_STATUS status;
        if (GetSystemPowerStatus(&status)) {
            return status.BatteryLifePercent;
        }
        return -1; // Error
    }

    static bool isCharging() {
        SYSTEM_POWER_STATUS status;
        if (GetSystemPowerStatus(&status)) {
            return status.ACLineStatus == 1; // 1 = plugged in
        }
        return false;
    }
};

class Notifier {
public:
    static void showMessage(const std::string& message, const std::string& title) {
        MessageBox(NULL, message.c_str(), title.c_str(), MB_OK | MB_ICONINFORMATION);
    }
};

class BatteryApp {
private:
    const int LOW_THRESHOLD = 20;   // configurable
    const int CHECK_INTERVAL = 60;  // seconds

public:
    void run() {
        while (true) {
            int battery = BatteryStatus::getBatteryPercentage();
            if (battery == -1) {
                Notifier::showMessage("Unable to retrieve battery status.", "Error");
            } else if (battery == 100 && BatteryStatus::isCharging()) {
                Notifier::showMessage("Battery is fully charged.", "Battery Status");
            } else if (battery <= LOW_THRESHOLD && !BatteryStatus::isCharging()) {
                Notifier::showMessage("Battery is low: " + std::to_string(battery) + "%", "Battery Warning");
            } else {
                std::cout << "Battery level: " << battery << "%" << std::endl;
            }

            // Sleep before checking again
            std::this_thread::sleep_for(std::chrono::seconds(CHECK_INTERVAL));
        }
    }
};

int main() {
    BatteryApp app;
    app.run();
    return 0;
}