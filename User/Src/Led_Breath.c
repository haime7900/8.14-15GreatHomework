#include "Led_Breath.h"
#include "math.h"
#include "tim.h"
static uint32_t phase, duty;
static uint16_t step_ms = 20; /* 2000ms / 100 步 */
static uint8_t breath_on = 0; /* 默认关 */
void Led_Breath_SetCmd(uint8_t on_off, uint16_t period_ms)
{
  breath_on = on_off ? 1 : 0;

  if (period_ms < 200)
    period_ms = 200; /* 防呆，别让周期太小 */
  if (period_ms > 10000)
    period_ms = 10000;
  step_ms = period_ms / 100;
  phase = 0; /* 收到新命令从暗处重新开始 */

  if (!breath_on)
  {
    /* 关：立刻把两路占空比清零，不等 Tick */
    duty = 0;
    __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_1, 0);
    __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_2, 0);
  }
}

uint16_t Led_Breath_GetStepMs(void)
{
  return step_ms;
}

float Led_Breath_GetBrightness(void)
{
  if (!breath_on)
  {
    return 0.0f;
  }

  return (float)duty / 1999.0f;
}

void Led_Breath_Init(void)
{
  /*打开通道*/
  HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_1);
  HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_2);
  /* 关呼吸灯 LED3、LED4（PWM 占空比清零） */
  __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_1, 0);
  __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_2, 0);
}

void breath_lights(void)
{
   if (!breath_on)
    {
        return;   /* 关着就什么都不做 */
    }
  phase = (phase + 1) % 100; /*默认一百步*/
  duty = (float)((1.0f - cosf(2 * 3.14159f * phase / 100)) * 0.5f * 1999.0f);
  __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_1, duty);
  __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_2, 1999 - duty);
}
