#include "FreeRTOS.h"
#include "app_main.h"
#include "core_riscv.h"
#include "system_ch32h417.h"
#include "task.h"

#include "ch32h417_hsem.h"
#include "ch32h417_pwr.h"
#include "ch32h417_rcc.h"

#define V5F_IMAGE_START_ADDR 0x00010000UL
#define CORE_SYNC_SEMAPHORE  HSEM_ID0

static TaskHandle_t default_task_handle;

static void default_task(void *pvParameters)
{
  (void)pvParameters;
  app_main();
}

static void wake_v5f_and_wait_ready(void)
{
  HSEM_ClearFlag(CORE_SYNC_SEMAPHORE);
  HSEM_ITConfig(CORE_SYNC_SEMAPHORE, ENABLE);
  NVIC_WakeUp_V5F(V5F_IMAGE_START_ADDR);
  NVIC->SCTLR |= (1U << 4);
  RCC_HB1PeriphClockCmd(RCC_HB1Periph_PWR, ENABLE);
  PWR_EnterSTOPMode(PWR_Regulator_ON, PWR_STOPEntry_WFE);
  HSEM_ClearFlag(CORE_SYNC_SEMAPHORE);
  HSEM_ITConfig(CORE_SYNC_SEMAPHORE, DISABLE);
}

int main(void)
{
  SystemInit();
  SystemAndCoreClockUpdate();
  wake_v5f_and_wait_ready();

  if (xTaskCreate(default_task, "default_task", (uint16_t)256, NULL,
                  (UBaseType_t)5, &default_task_handle) == pdPASS)
  {
    vTaskStartScheduler();
  }

  for (;;)
  {
  }
}
