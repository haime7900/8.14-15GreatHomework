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
    if (hcan->Instance != CAN1)
    {
        return;
    }

    if (HAL_CAN_GetRxMessage(hcan, CAN_RX_FIFO0, &RxHeader, RxData) == HAL_OK)
    {
        msg.id = (RxHeader.IDE == CAN_ID_EXT) ? RxHeader.ExtId : RxHeader.StdId;
        memcpy(msg.data, RxData, 8);
        osMessageQueuePut(can_rx_queue, &msg, 0, 0);
    }
}