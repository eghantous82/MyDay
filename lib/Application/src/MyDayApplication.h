#pragma once
#ifdef _WIN32
#include "../MockEink/Adafruit_GFX.h"
#else
#include <Adafruit_GFX.h>
#endif

#include <vector>
#include <time.h>
#include "Application.h"

class MyDayApplication : public Application {
public:
    MyDayApplication(IDataRetriever& retriever,
        Secrets& secrets, 
        unsigned int quadrantWidth,
        unsigned int quadrantHeight) : Application(retriever, secrets, quadrantWidth, quadrantHeight), _freezerTemp(0)
    {}
    void renderMlbInfo(Adafruit_GFX& display);
    void renderNhlInfo(Adafruit_GFX& display);
    void renderBlynkInfo(Adafruit_GFX& display);
    void renderGoogleInfo(Adafruit_GFX& display);
    void renderMarketInfo(Adafruit_GFX& display);
    
    int _freezerTemp;
};