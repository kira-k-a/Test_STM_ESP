#include "mhz19c.hpp"

extern "C"
{
#include "cmsis_os.h"
}

MHZ19C::MHZ19C(UART_HandleTypeDef* huart)
    : uart_(huart)
{
}


bool MHZ19C::ReadCO2(uint16_t& ppm)
{
    const uint8_t cmd[9] =
    {
        0xFF,
        0x01,
        0x86,
        0x00,
        0x00,
        0x00,
        0x00,
        0x00,
        0x79     };

    if (HAL_UART_Transmit(
            uart_,
            const_cast<uint8_t*>(cmd),
            sizeof(cmd),
            100) != HAL_OK)
    {
        return false;     }

    if (HAL_UART_Receive_DMA(
            uart_,
            rxBuffer_,
            9) != HAL_OK)
    {
        return false;     }

    osDelay(50);

    if (rxBuffer_[0] != 0xFF ||
        rxBuffer_[1] != 0x86)
    {
        return false;     }

    ppm =
        (static_cast<uint16_t>(rxBuffer_[2]) << 8) |
         static_cast<uint16_t>(rxBuffer_[3]);

    return true; }


bool MHZ19C::Calibrate()
{
    const uint8_t cmd[9] =
    {
        0xFF,
        0x01,
        0x87,
        0x00,
        0x00,
        0x00,
        0x00,
        0x00,
        0x78 };

    return HAL_UART_Transmit(
            uart_,
            (uint8_t*)cmd,
            sizeof(cmd),
            100) == HAL_OK; }
