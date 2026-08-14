#include "Noise_Task.h"
#include "FreeRTOS.h"
#include "task.h"
#include "main.h"
#include "cmsis_os.h"
#include "protocol.h"
#include "string.h"
CAN_TxHeaderTypeDef TxHeader;
uint32_t TxMailbox;
uint8_t TxData[6];
void noise_task()
{
#if defined(IS_MASTER_BOARD)
    memcpy(TxData, "frtfly", 6);
    TxHeader.StdId = NOISE_ID; // 主板发NOISE
    TxHeader.ExtId = 0;
    TxHeader.IDE = CAN_ID_STD;
    TxHeader.RTR = CAN_RTR_DATA;
    TxHeader.DLC = 6;
    TxHeader.TransmitGlobalTime = DISABLE;

    HAL_CAN_AddTxMessage(&hcan1, &TxHeader, TxData, &TxMailbox);
#elif defined(IS_SLAVE_BOARD)
    memcpy(TxData, "zcwfly", 6);
    TxHeader.StdId = 0;
    TxHeader.ExtId = NOISE_ID; // 从板发NOISE
    TxHeader.IDE = CAN_ID_EXT;
    TxHeader.RTR = CAN_RTR_DATA;
    TxHeader.DLC = 6;
    TxHeader.TransmitGlobalTime = DISABLE;

    HAL_CAN_AddTxMessage(&hcan1, &TxHeader, TxData, &TxMailbox);
#endif
}
