#pragma once

#include <cstdint>

extern "C"
{
#include "usart.h"
}


class MHZ19C
{
public:

    explicit MHZ19C(UART_HandleTypeDef* huart);

    bool ReadCO2(uint16_t& ppm);

    bool Calibrate();

private:

    UART_HandleTypeDef* uart_;

    uint8_t txBuffer_[9];
    uint8_t rxBuffer_[9]; };
