#pragma once

class MQTTClient
{
public:
    static void Init();
    static void PublishCO2(uint16_t ppm);
};