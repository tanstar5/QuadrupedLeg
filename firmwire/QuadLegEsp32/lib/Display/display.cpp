#include "display.h"

DisplayLocomotion::DisplayLocomotion(Adafruit_SH1106G* display) {
    this->display = display;
    current_message[0] = '\0';
}

void DisplayLocomotion::setupDisplay(uint8_t i2c_address) {
    display->begin(i2c_address, true);
    display->clearDisplay();
    display->setTextSize(1);
    display->setTextColor(SH110X_WHITE);
    display->setCursor(0, 0);
    display->display();
}

void DisplayLocomotion::clearDisplay() {
    current_message[0] = '\0';
    display->clearDisplay();
    display->display();
}

uint8_t DisplayLocomotion::countLines() const {
    if (current_message[0] == '\0') return 0;

    uint8_t lines = 1;
    for (const char* p = current_message; *p; ++p) {
        if (*p == '\n') lines++;
    }
    return lines;
}
