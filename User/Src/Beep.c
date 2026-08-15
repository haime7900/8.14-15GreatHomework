#include "Beep.h"
#include "main.h"
#include "cmsis_os.h"
void Beep(uint8_t count)
{
    for (uint8_t i = 0; i < count; i++)
    {
        HAL_GPIO_WritePin(Beep_GPIO_Port, Beep_Pin, GPIO_PIN_SET);
        osDelay(100);                        /* 任务里也可以调用osDelay()，注意包含cmsis_os.h */
        HAL_GPIO_WritePin(Beep_GPIO_Port, Beep_Pin, GPIO_PIN_RESET);
        osDelay(100);
    }
}
