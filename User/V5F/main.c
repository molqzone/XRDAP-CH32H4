#include "FreeRTOS.h"
#include "app_main.h"
#include "core_riscv.h"
#include "system_ch32h417.h"
#include "task.h"

#include "ch32h417_hsem.h"

#define CORE_SYNC_SEMAPHORE HSEM_ID0

static TaskHandle_t default_task_handle;

static void default_task(void *pvParameters)
{
  (void)pvParameters;
  app_main();
}

static void signal_v3f_ready(void)
{
  while (HSEM_FastTake(CORE_SYNC_SEMAPHORE) != READY)
  {
  }

  HSEM_ReleaseOneSem(CORE_SYNC_SEMAPHORE, 0);
}

int main(void)
{
  SystemAndCoreClockUpdate();
  signal_v3f_ready();

  if (xTaskCreate(default_task, "default_task", (uint16_t)256, NULL,
                  (UBaseType_t)5, &default_task_handle) == pdPASS)
  {
    vTaskStartScheduler();
  }

  for (;;)
  {
  }
}
