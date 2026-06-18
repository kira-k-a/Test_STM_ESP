#pragma once
#include "stm32f1xx_hal.h"
#include <cstdint>

class MHZ19C {
public:
    MHZ19C(UART_HandleTypeDef* huart);

    void init();
    void calibrateZero();
    void requestCO2();
    bool readCO2(uint16_t &ppm);

private:
    UART_HandleTypeDef* uart;

    uint8_t txFrame[9];
    uint8_t rxFrame[9];

    void buildRequest();
    uint8_t checksum(uint8_t* data);
};
