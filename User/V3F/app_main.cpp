#include "app_main.h"

#include "FreeRTOS.h"
#include "task.h"

#include "ch32_gpio.hpp"
#include "ch32_timebase.hpp"

extern "C" void app_main(void)
{
  LibXR::CH32Timebase timebase;
  LibXR::CH32GPIO led(GPIOE, GPIO_Pin_2);

  while (true)
  {
    led.Write(true);
    vTaskDelay(pdMS_TO_TICKS(400));
    led.Write(false);
    vTaskDelay(pdMS_TO_TICKS(400));
  }
}
