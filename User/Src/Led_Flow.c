#include "Led_Flow.h"
#include "main.h"
/* 流水灯：TIM2 每 300ms 把 led_count 清零，检测到 0 就切换 LED1/LED2 */
void running_lights(void)
{
    static uint8_t run_led = 0;

    run_led = !run_led;
    if (run_led)
    {
        HAL_GPIO_WritePin(LED1_GPIO_Port, LED1_Pin, GPIO_PIN_SET);
        HAL_GPIO_WritePin(LED2_GPIO_Port, LED2_Pin, GPIO_PIN_RESET);
    }
    else
    {
        HAL_GPIO_WritePin(LED1_GPIO_Port, LED1_Pin, GPIO_PIN_RESET);
        HAL_GPIO_WritePin(LED2_GPIO_Port, LED2_Pin, GPIO_PIN_SET);
    }
}