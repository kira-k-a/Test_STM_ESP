#include "co2_data.hpp"
#include "queues.hpp"
#include "can_task.hpp"

#include "co2_can_protocol.hpp"

extern "C"
{
#include "can.h"
}

extern CAN_HandleTypeDef hcan;

static CANProtocol canProtocol(&hcan);

void CANTask_RunOnce()
{
    CO2Data data;

    if(xQueueReceive(
           g_canQueue,
           &data,
           pdMS_TO_TICKS(100))
       == pdTRUE)
    {
        canProtocol.sendCO2(
            data.ppm
        );
    }
}
