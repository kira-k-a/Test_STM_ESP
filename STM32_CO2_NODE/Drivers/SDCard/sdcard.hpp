#pragma once

#include <cstdint>

extern "C"
{
#include "ff.h"
}

class SDCard
{
public:

    bool Init();

    bool AppendCO2(uint32_t timestamp, uint16_t ppm);

private:

    FATFS fs;
};
