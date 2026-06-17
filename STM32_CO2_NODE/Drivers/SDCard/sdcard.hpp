#pragma once

#include <cstdint>

class SDCard
{
public:

    bool Init();

    bool AppendCO2(uint32_t timestamp,
                   uint16_t ppm);
};
