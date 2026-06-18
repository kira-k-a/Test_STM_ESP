#include "FreeRTOS.h"
#include "task.h"
#include "semphr.h"

#include "usart.h"

#include "mhz19c.hpp"

extern MHZ19C* g_mhz19c;

extern "C"
void HAL_UART_RxCpltCallback(
    UART_HandleTypeDef* huart)
{
    extern UART_HandleTypeDef huart1;

    if(huart == &huart1)
    {
        BaseType_t hpw = pdFALSE;

        xSemaphoreGiveFromISR( g_mhz19c->GetRxSemaphore(), &hpw);

        portYIELD_FROM_ISR(hpw);
    }
}
