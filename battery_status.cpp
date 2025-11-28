#include <windows.h>
#include <iostream>
#include <fstream>
#include <string>
#include <ctime>

class BatteryStatus {
public:
    static int getBatteryPercentage() {
        SYSTEM_POWER_STATUS status;
        if (GetSystemPowerStatus(&status)) {
            return status.BatteryLifePercent;
        }
        return -1; // Error case
    }

    static bool isCharging() {
        SYSTEM_POWER_STATUS status;
        if (GetSystemPowerStatus(&status)) {
            return status.ACLineStatus == 1; // 1 = plugged in
        }
        return false;
    }
};

class Logger {
private:
    std::ofstream logFile;

public:
    Logger(const std::string& filename) {
        logFile.open(filename, std::ios::app); // append mode
    }

    ~Logger() {
        if (logFile.is_open()) {
            logFile.close();
        }
    }

    void log(const std::string& message) {
        if (logFile.is_open()) {
            // Add timestamp
            std::time_t now = std::time(nullptr);
            char* dt = std::ctime(&now);
            dt[strlen(dt)-1] = '\0'; // remove newline
            logFile << "[" << dt << "] " << message << std::endl;
        }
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
    const int LOW_THRESHOLD = 20;   // configurable threshold
    const int CHECK_INTERVAL = 30;  // seconds
    bool lastChargingState = false; // track previous charger state
    Logger logger;

public:
    BatteryApp() : logger("battery_log.txt") {} // log file name

    void run() {
        while (true) {
            int battery = BatteryStatus::getBatteryPercentage();
            bool charging = BatteryStatus::isCharging();

            // Detect charger connect/disconnect
            if (charging != lastChargingState) {
                if (charging) {
                    Notifier::showMessage("Charger connected.", "Power Status");
                    logger.log("Charger connected.");
                } else {
                    Notifier::showMessage("Charger disconnected.", "Power Status");
                    logger.log("Charger disconnected.");
                }
                lastChargingState = charging;
            }

            // Battery notifications
            if (battery == -1) {
                Notifier::showMessage("Unable to retrieve battery status.", "Error");
                logger.log("Error: Unable to retrieve battery status.");
            } else if (battery == 100 && charging) {
                Notifier::showMessage("Battery is fully charged.", "Battery Status");
                logger.log("Battery fully charged.");
            } else if (battery <= LOW_THRESHOLD && !charging) {
                Notifier::showMessage("Battery is low: " + std::to_string(battery) + "%", "Battery Warning");
                logger.log("Battery low: " + std::to_string(battery) + "%");
            } else {
                logger.log("Battery level: " + std::to_string(battery) + "%" + (charging ? " (Charging)" : " (On Battery)"));
            }

            // Sleep before next check
            Sleep(CHECK_INTERVAL * 1000);
        }
    }
};

int main() {
    BatteryApp app;
    app.run();
    return 0;
}