#include "sd_task.hpp"
#include "sdcard.hpp"
#include "queues.hpp"

extern SDCardLogger sd;

void SDTask_Run() {
    CO2Data data;

    while (1) {
        if (xQueueReceive(g_sdQueue, &data, portMAX_DELAY)) {
            char line[64];
            sprintf(line, "CO2:%d t:%lu", data.ppm, data.timestamp);
            sd.write(line);
        }
    }
}
