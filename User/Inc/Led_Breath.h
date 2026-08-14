#ifndef LED_BREATH_H
#define LED_BREATH_H
#include "main.h"
void Led_Breath_SetCmd(uint8_t on_off, uint16_t period_ms);
void breath_lights();
void Led_Breath_Init();
uint16_t Led_Breath_GetStepMs(void);
float Led_Breath_GetBrightness(void);
#endif/*LED_BREATH_H*/
