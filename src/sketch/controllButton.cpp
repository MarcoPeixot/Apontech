#include "controllButton.h"

ControllButton::ControllButton(int pin, void (*callback)()) {
    buttonPin = pin;
    funcPtr = callback;
    debounceDelay = 50;
    buttonState = LOW;
    lastButtonState = LOW;
    lastDebounceTime = 0;
}

void ControllButton::beginButton() {
    pinMode(buttonPin, INPUT);
}

void ControllButton::checkButton() {
    currentTime = millis();
    int reading = digitalRead(buttonPin);

    if (reading != lastButtonState) {
        lastDebounceTime = currentTime;
    }

    if ((currentTime - lastDebounceTime) > debounceDelay) {
        if (reading == HIGH && buttonState == LOW) {
            funcPtr();
        }
        buttonState = reading;
    }

    lastButtonState = reading;
}
