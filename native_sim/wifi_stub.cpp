#include "wifi_transfer.h"
#include "menu.h"
#include <esp_system.h>
#include <M5Unified.h>

[[noreturn]] void fileTransferRun() {
    menuMessage("Wi-Fi Transfer", "Disabled in SDL simulator", 1500);
    esp_restart();
    for (;;) {
        delay(100);
    }
}
