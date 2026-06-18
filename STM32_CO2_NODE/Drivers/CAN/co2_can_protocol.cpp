#include "co2_can_protocol.hpp"

CANProtocol::CANProtocol(CAN_HandleTypeDef* hcan)
    : can(hcan)
{
    txHeader.StdId = 0x101;
    txHeader.IDE = CAN_ID_STD;
    txHeader.RTR = CAN_RTR_DATA;
    txHeader.DLC = 2;
}

bool CANProtocol::sendCO2(uint16_t ppm) {
    data[0] = ppm >> 8;
    data[1] = ppm & 0xFF;

    uint32_t mailbox;
    return HAL_CAN_AddTxMessage(can, &txHeader, data, &mailbox) == HAL_OK;
}

bool CANProtocol::receiveCO2(uint16_t &ppm) {
    CAN_RxHeaderTypeDef rxHeader;
    uint8_t rxData[8];

    if (HAL_CAN_GetRxFifoFillLevel(can, CAN_RX_FIFO0) == 0)
        return false;

    HAL_CAN_GetRxMessage(can, CAN_RX_FIFO0, &rxHeader, rxData);

    ppm = (rxData[0] << 8) | rxData[1];
    return true;
}
