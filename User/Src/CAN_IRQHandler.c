#include "CAN_IRQHandler.h"
#include "protocol.h"
#include "FreeRTOS.h"
#include "task.h"
#include "main.h"
#include "cmsis_os.h"
#include "string.h"
CAN_RxHeaderTypeDef RxHeader;
uint8_t RxData[8];
 CanMsg_t msg;
/* 全局命令区，CAN 中断写，主循环读 */
void HAL_CAN_RxFifo0MsgPendingCallback(CAN_HandleTypeDef *hcan)
{
   
    if (hcan->Instance == CAN2)  //据说CAN1坏了只能接收CAN2
    {
        if (HAL_CAN_GetRxMessage(hcan, CAN_RX_FIFO0, &RxHeader, RxData) == HAL_OK)
        {
                msg.id = RxHeader.StdId; //只收标准帧
                memcpy(msg.data,RxData,8); //拼好帧
                osMessageQueuePut(can_rx_queue,&msg,0,0); 
        }
    }
    else if (hcan->Instance == CAN1)
    {
        if (HAL_CAN_GetRxMessage(hcan, CAN_RX_FIFO0, &RxHeader, RxData) == HAL_OK)
        {
        }
    }
}