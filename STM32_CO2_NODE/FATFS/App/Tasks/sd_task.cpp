#include "sd_task.hpp"

#include "sdcard.hpp"
#include "queues.hpp"
#include "co2_data.hpp"

#include <cstdio>

extern SDCardLogger sd;

void SDTask_RunOnce()
{
    CO2Data data;

    if(xQueueReceive(
            g_sdQueue,
            &data,
            pdMS_TO_TICKS(100))
       == pdTRUE)
    {
        char line[64];

        sprintf(
            line,
            "CO2:%u t:%lu\r\n",
            data.ppm,
            data.timestamp
        );

        sd.write(line);
    }
}
