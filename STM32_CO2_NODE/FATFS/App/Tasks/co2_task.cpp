#include "co2_task.hpp"
#include "mhz19c.hpp"
#include "queues.hpp"
#include "co2_data.hpp"

extern MHZ19C sensor;

void CO2Task_Run() {
    uint16_t ppm;

    while (1) {
        sensor.requestCO2();
        HAL_Delay(100);

        if (sensor.readCO2(ppm)) {
            CO2Data data;
            data.ppm = ppm;
            data.timestamp = HAL_GetTick();

            xQueueSend(g_sdQueue, &data, 0);
            xQueueSend(g_canQueue, &data, 0);
        }

        osDelay(1000);
    }
}
