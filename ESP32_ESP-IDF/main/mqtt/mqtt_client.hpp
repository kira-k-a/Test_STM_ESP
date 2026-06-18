#pragma once

#include <string.h>

class MQTTClient
{
public:
    static void Init();
    static void PublishCO2(uint16_t ppm);
};