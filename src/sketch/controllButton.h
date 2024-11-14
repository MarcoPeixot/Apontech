#ifndef ControlButton_h
#define ControlButton_h

#include "Arduino.h"

class ControllButton {
    public:
        int buttonPin;
        int buttonState;
        int lastButtonState;
        unsigned long currentTime;
        unsigned long lastDebounceTime;
        unsigned long debounceDelay;
        void (*funcPtr)();

        ControllButton(int pin, void (*callback)());
        void beginButton();
        void checkButton();
};

#endif
