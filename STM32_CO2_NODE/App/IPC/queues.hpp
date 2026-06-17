#pragma once

extern "C"
{
#include "FreeRTOS.h"
#include "queue.h"
}

extern QueueHandle_t g_sdQueue;
extern QueueHandle_t g_canQueue;
