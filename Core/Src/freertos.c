/* USER CODE BEGIN Header */
/**
 ******************************************************************************
 * File Name          : freertos.c
 * Description        : Code for freertos applications
 ******************************************************************************
 * @attention
 *
 * Copyright (c) 2026 STMicroelectronics.
 * All rights reserved.
 *
 * This software is licensed under terms that can be found in the LICENSE file
 * in the root directory of this software component.
 * If no LICENSE file comes with this software, it is provided AS-IS.
 *
 ******************************************************************************
 */
/* USER CODE END Header */

/* Includes ------------------------------------------------------------------*/
#include "FreeRTOS.h"
#include "task.h"
#include "main.h"
#include "cmsis_os.h"
#include "Led_Breath.h"
#include "Led_Flow.h"
#include "Beep.h"
#include "protocol.h"
#include "Noise_Task.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
/* USER CODE BEGIN Variables */
osMessageQueueId_t can_rx_queue;
osMessageQueueId_t breath_cmd_queue;
osMessageQueueId_t beep_queue;
#if defined(IS_MASTER_BOARD)
osMessageQueueId_t uart_rx_queue;
osMessageQueueId_t vofa_tx_queue;
#endif
/* USER CODE END Variables */
/* Definitions for LEDTask */
osThreadId_t LEDTaskHandle;
const osThreadAttr_t LEDTask_attributes = {
    .name = "LEDTask",
    .stack_size = 128 * 4,
    .priority = (osPriority_t)osPriorityNormal,
};
/* Definitions for buzzerTask */
osThreadId_t buzzerTaskHandle;
const osThreadAttr_t buzzerTask_attributes = {
    .name = "buzzerTask",
    .stack_size = 128 * 4,
    .priority = (osPriority_t)osPriorityLow,
};
/* Definitions for CANTask */
osThreadId_t CANTaskHandle;
const osThreadAttr_t CANTask_attributes = {
    .name = "CANTask",
    .stack_size = 128 * 4,
    .priority = (osPriority_t)osPriorityLow,
};
/* Definitions for NoiseTask */
osThreadId_t NoiseTaskHandle;
const osThreadAttr_t NoiseTask_attributes = {
    .name = "NoiseTask",
    .stack_size = 128 * 4,
    .priority = (osPriority_t)osPriorityLow,
};
/* Definitions for UARTTask */
osThreadId_t UARTTaskHandle;
const osThreadAttr_t UARTTask_attributes = {
    .name = "UARTTask",
    .stack_size = 128 * 4,
    .priority = (osPriority_t)osPriorityLow,
};
/* Definitions for BreathTask */
osThreadId_t BreathTaskHandle;
const osThreadAttr_t BreathTask_attributes = {
    .name = "BreathTask",
    .stack_size = 128 * 4,
    .priority = (osPriority_t)osPriorityLow,
};

/* Private function prototypes -----------------------------------------------*/
/* USER CODE BEGIN FunctionPrototypes */

/* USER CODE END FunctionPrototypes */

void LED_Task(void *argument);
void buzzer_Task(void *argument);
void CAN_Task(void *argument);
void Noise_Task(void *argument);
void UART_Task(void *argument);
void Breath_Task(void *argument);

void MX_FREERTOS_Init(void); /* (MISRA C 2004 rule 8.1) */

/**
 * @brief  FreeRTOS initialization
 * @param  None
 * @retval None
 */
void MX_FREERTOS_Init(void)
{
  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* USER CODE BEGIN RTOS_MUTEX */
  /* add mutexes, ... */
  /* USER CODE END RTOS_MUTEX */

  /* USER CODE BEGIN RTOS_SEMAPHORES */
  /* add semaphores, ... */
  /* USER CODE END RTOS_SEMAPHORES */

  /* USER CODE BEGIN RTOS_TIMERS */
  /* start timers, add new ones, ... */
  /* USER CODE END RTOS_TIMERS */

  /* USER CODE BEGIN RTOS_QUEUES */
  can_rx_queue = osMessageQueueNew(16, sizeof(CanMsg_t), NULL);
  breath_cmd_queue = osMessageQueueNew(4, sizeof(BreathCmd_t), NULL);
  beep_queue = osMessageQueueNew(4, sizeof(uint8_t), NULL);

#if defined(IS_MASTER_BOARD)
  uart_rx_queue = osMessageQueueNew(64, sizeof(uint8_t[5]), NULL);
#endif
  /* add queues, ... */
  /* USER CODE END RTOS_QUEUES */

  /* Create the thread(s) */
  /* creation of LEDTask */
  LEDTaskHandle = osThreadNew(LED_Task, NULL, &LEDTask_attributes);

  /* creation of buzzerTask */
  buzzerTaskHandle = osThreadNew(buzzer_Task, NULL, &buzzerTask_attributes);

  /* creation of CANTask */
  CANTaskHandle = osThreadNew(CAN_Task, NULL, &CANTask_attributes);

  /* creation of NoiseTask */
  NoiseTaskHandle = osThreadNew(Noise_Task, NULL, &NoiseTask_attributes);

  /* creation of UARTTask */
#if defined(IS_MASTER_BOARD)
  UARTTaskHandle = osThreadNew(UART_Task, NULL, &UARTTask_attributes);
#endif
  /* creation of BreathTask */
  BreathTaskHandle = osThreadNew(Breath_Task, NULL, &BreathTask_attributes);

  /* USER CODE BEGIN RTOS_THREADS */
  /* add threads, ... */
  /* USER CODE END RTOS_THREADS */

  /* USER CODE BEGIN RTOS_EVENTS */
  /* add events, ... */
  /* USER CODE END RTOS_EVENTS */
}

/* USER CODE BEGIN Header_LED_Task */
/**
 * @brief  Function implementing the LEDTask thread.
 * @param  argument: Not used
 * @retval None
 */
/* USER CODE END Header_LED_Task */
void LED_Task(void *argument)
{
  /* USER CODE BEGIN LED_Task */
  uint32_t last = osKernelGetTickCount(); /* 必须初始化 */
  /* Infinite loop */
  for (;;)
  {
    last += 100;
    osDelayUntil(last);
    running_lights();
  }
  /* USER CODE END LED_Task */
}

/* USER CODE BEGIN Header_buzzer_Task */
/**
 * @brief Function implementing the buzzerTask thread.
 * @param argument: Not used
 * @retval None
 */
/* USER CODE END Header_buzzer_Task */
void buzzer_Task(void *argument)
{
  uint8_t count;
  /* USER CODE BEGIN buzzer_Task */

  /* Infinite loop */
  for (;;)
  {
    osMessageQueueGet(beep_queue, &count, 0, osWaitForever); // 没有消息就不执行
    if (!count)
      continue; // 没有消息就滚
    if (count > 20)
      count = 20;
    Beep(count);
  }
  /* USER CODE END buzzer_Task */
}

/* USER CODE BEGIN Header_CAN_Task */
/**
 * @brief Function implementing the CANTask thread.
 * @param argument: Not used
 * @retval None
 */
/* USER CODE END Header_CAN_Task */
void CAN_Task(void *argument)
{
  /* USER CODE BEGIN CAN_Task */
  CanMsg_t Msg;
  /* Infinite loop */
  for (;;)
  {
    osMessageQueueGet(can_rx_queue, &Msg, 0, osWaitForever); // 没有指令就睡觉
    if (Msg.id == BEEP_ID)
    {
      osMessageQueuePut(beep_queue, &Msg.data[0], 0, 0); // 取出来蜂鸣器要响几次
      continue;
    }
#if defined(IS_MASTER_BOARD)
    /* 主板：收到从板的 float，转给 VOFA 任务打波 */
    if (Msg.id == FLOAT_ID)
    {
      /* 取出 float，组 VOFA 消息放进 vofa_tx_queue */
    }
#elif defined(IS_SLAVE_BOARD)
    /* 从板：收到主板的呼吸灯指令 */
    if (Msg.id == CMD_ID)
    {
      BreathCmd_t cmd;
      cmd.on_off = Msg.data[0];
      cmd.period_ms = (Msg.data[1] << 8) | Msg.data[2]; // 拼好周期
      osMessageQueuePut(breath_cmd_queue, &cmd, 0, 0);
    }
#endif
  }
  /* USER CODE END CAN_Task */
}

/* USER CODE BEGIN Header_Noise_Task */
/**
 * @brief Function implementing the NoiseTask thread.
 * @param argument: Not used
 * @retval None
 */
/* USER CODE END Header_Noise_Task */
void Noise_Task(void *argument)
{
  /* USER CODE BEGIN Noise_Task */
  uint32_t last = osKernelGetTickCount(); /* 必须初始化 */
  /* Infinite loop */
  for (;;)
  {
    last += 2;
    osDelayUntil(last);
    noise_task();
  }
  /* USER CODE END Noise_Task */
}

/* USER CODE BEGIN Header_UART_Task */
/**
 * @brief Function implementing the UARTTask thread.
 * @param argument: Not used
 * @retval None
 */
/* USER CODE END Header_UART_Task */
void UART_Task(void *argument)
{
  /* USER CODE BEGIN UART_Task */
  uint8_t frame[5]; // 收队列一帧UART
  BreathCmd_t cmd;
  /* Infinite loop */
  for (;;)
  {
    osMessageQueueGet(uart_rx_queue, frame, 0, osWaitForever);

    /* 保险起见再验一次，不合法就丢掉 */
    if (frame[0] != 0xA5 || frame[4] != 0x5A)
    {
      continue;
    }
    cmd.on_off = frame[1];
    cmd.period_ms = (frame[2] << 8) | frame[3];
    osMessageQueuePut(breath_cmd_queue, &cmd, 0, 0); // 主板自己执行呼吸灯
    /*给副板通过CAN发消息，亮灯啦*/
    uint8_t TxData[8];
    TxData[0]=cmd.on_off;
    TxData[1]=(uint8_t)(cmd.period_ms>>8);
    TxData[2]=(uint8_t)(cmd.period_ms &0xFF);   //1和2位各存八位
    CAN_TxHeaderTypeDef TxHeader;
    uint32_t TxMailbox;
    TxHeader.StdId = CMD_ID; // 主板发CMD
    TxHeader.ExtId = 0;
    TxHeader.IDE = CAN_ID_STD;
    TxHeader.RTR = CAN_RTR_DATA;
    TxHeader.DLC = 8;
    TxHeader.TransmitGlobalTime = DISABLE;
    HAL_CAN_AddTxMessage(&hcan1,&TxHeader,TxData,&TxMailbox);
  }
  /* USER CODE END UART_Task */
}

/* USER CODE BEGIN Header_Breath_Task */
/**
 * @brief Function implementing the BreathTask thread.
 * @param argument: Not used
 * @retval None
 */
/* USER CODE END Header_Breath_Task */
void Breath_Task(void *argument)
{
  /* USER CODE BEGIN Breath_Task */
  uint32_t last = osKernelGetTickCount();
  BreathCmd_t cmd;
  osStatus_t is_success; // 用于接收出队返回值，如果有新的指令马上更新周期
  Led_Breath_Init();
  /* Infinite loop */
  for (;;)
  {
    last += Led_Breath_GetStepMs(); // 每一次读取新的周期时间
    osDelayUntil(last);
    is_success = osMessageQueueGet(breath_cmd_queue, &cmd, 0, 0); /* 有命令就取，没有就跳过 */
    if (is_success == osOK)
      Led_Breath_SetCmd(cmd.on_off, cmd.period_ms);
    breath_lights();
  }
  /* USER CODE END Breath_Task */
}

/* Private application code --------------------------------------------------*/
/* USER CODE BEGIN Application */

/* USER CODE END Application */
