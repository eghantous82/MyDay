#pragma once
#include <ArduinoOTA.h>

class OTAHelper {
public:

    OTAHelper();

    void setupOTA(); 
    
    void handle() {
        ArduinoOTA.handle();
    }

private:
};