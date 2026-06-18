/* Includes ------------------------------------------------------------------*/
#include "FreeRTOS.h"
#include "task.h"
#include "cmsis_os.h"
#include "main.h"

#include "queue.h"

/* USER CODE BEGIN Includes */
#include "co2_data.hpp"
#include "queues.hpp"
#include "co2_task.hpp"
#include "sd_task.hpp"
#include "can_task.hpp"
/* USER CODE END Includes */

/* Private variables ---------------------------------------------------------*/

/* Queue handles */
QueueHandle_t g_sdQueue = NULL;
QueueHandle_t g_canQueue = NULL;

/* Task handles */
osThreadId_t CO2TaskHandle;
osThreadId_t SDTaskHandle;
osThreadId_t CANTaskHandle;

/* Task attributes */
const osThreadAttr_t CO2Task_attributes =
{
  .name = "CO2Task",
  .stack_size = 256 * 4,
  .priority = (osPriority_t) osPriorityNormal,
};

const osThreadAttr_t SDTask_attributes =
{
  .name = "SDTask",
  .stack_size = 512 * 4,
  .priority = (osPriority_t) osPriorityNormal,
};

const osThreadAttr_t CANTask_attributes =
{
  .name = "CANTask",
  .stack_size = 256 * 4,
  .priority = (osPriority_t) osPriorityNormal,
};

/* Function prototypes */
void StartCO2Task(void *argument);
void StartSDTask(void *argument);
void StartCANTask(void *argument);

/* FreeRTOS init ------------------------------------------------------------*/
void MX_FREERTOS_Init(void)
{
  /* Create queues */
  g_sdQueue  = xQueueCreate(10, sizeof(CO2Data));
  g_canQueue = xQueueCreate(10, sizeof(CO2Data));

  if (g_sdQueue == NULL || g_canQueue == NULL)
  {
    Error_Handler();
  }

  /* Create tasks */
  CO2TaskHandle = osThreadNew(StartCO2Task, NULL, &CO2Task_attributes);
  SDTaskHandle  = osThreadNew(StartSDTask,  NULL, &SDTask_attributes);
  CANTaskHandle = osThreadNew(StartCANTask, NULL, &CANTask_attributes);
}

/* ---------------- TASKS --------------------------------------------------*/

void StartCO2Task(void *argument)
{
  (void)argument;

  for (;;)
  {
    CO2Task_RunOnce();
    osDelay(1000);
  }
}

/* SD Task */
void StartSDTask(void *argument)
{
  (void)argument;

  for (;;)
  {
    SDTask_RunOnce();
    osDelay(10);
  }
}

/* CAN Task */
void StartCANTask(void *argument)
{
    (void)argument;

    for(;;)
    {
        CANTask_RunOnce();
    }
}
