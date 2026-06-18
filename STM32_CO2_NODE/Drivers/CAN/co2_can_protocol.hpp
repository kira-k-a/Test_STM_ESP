#pragma once
#include "stm32f1xx_hal.h"
#include <cstdint>

struct CO2Frame {
    uint16_t ppm;
    uint32_t timestamp;
};

class CANProtocol {
public:
    CANProtocol(CAN_HandleTypeDef* hcan);

    bool sendCO2(uint16_t ppm);
    bool receiveCO2(uint16_t &ppm);

private:
    CAN_HandleTypeDef* can;

    CAN_TxHeaderTypeDef txHeader;
    uint8_t data[8];
};
