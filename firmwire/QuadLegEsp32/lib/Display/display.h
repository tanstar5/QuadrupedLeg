#ifndef display_h
#define display_h
#include <Arduino.h>
#include <Adafruit_SH110X.h>

#define DISPLAY_BUFFER_SIZE 128
#define MAX_LINES 8

class DisplayLocomotion {
public:
    DisplayLocomotion(Adafruit_SH1106G* display);
    void setupDisplay(uint8_t i2c_address);

    template<typename T>
    void writeNewMessage(const T& value);

    template<typename T>
    void writeMessage(const T& value);

    void clearDisplay();

private:
    Adafruit_SH1106G* display;
    char current_message[DISPLAY_BUFFER_SIZE];
    uint8_t countLines() const;
};

template<typename T>
void DisplayLocomotion::writeNewMessage(const T& value) {
    current_message[0] = '\0';
    display->clearDisplay();
    display->setCursor(0, 0);
    display->println(value);
    snprintf(current_message, DISPLAY_BUFFER_SIZE, "%s", String(value).c_str());
    display->display();
}

template<typename T>
void DisplayLocomotion::writeMessage(const T& value) {
    char new_value[32];
    snprintf(new_value, sizeof(new_value), "%s", String(value).c_str());

    // Avoid duplicate consecutive lines
    if (strcmp(current_message, new_value) == 0) {
        return;
    }

    if (countLines() >= MAX_LINES) {
        char* first_newline = strchr(current_message, '\n');
        if (first_newline != nullptr) {
            memmove(
                current_message,
                first_newline + 1,
                strlen(first_newline + 1) + 1
            );
        } else {
            current_message[0] = '\0';
        }
    }
    if (current_message[0] != '\0') {
        strncat(
            current_message,
            "\n",
            DISPLAY_BUFFER_SIZE - strlen(current_message) - 1
        );
    }
    strncat(
        current_message,
        new_value,
        DISPLAY_BUFFER_SIZE - strlen(current_message) - 1
    );
    display->clearDisplay();
    display->setCursor(0, 0);
    display->println(current_message);
    display->display();
}
#endif