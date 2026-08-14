#include "UART_IRQHandler.h"
#include "cmsis_os.h"
#include "protocol.h" /* uart_rx_queue */
#if defined(IS_MASTER_BOARD)
uint8_t rx_buffer[5] = {0};

void UART_Start_Receive()
{
    HAL_UARTEx_ReceiveToIdle_IT(&huart1, rx_buffer, 5);

}
void HAL_UARTEx_RxEventCallback(UART_HandleTypeDef *huart, uint16_t Size)
{
    if (huart->Instance == USART1)
    {
        if (Size == 5 && rx_buffer[0] == 0xA5 && rx_buffer[4] == 0x5A)
        {
            osMessageQueuePut(uart_rx_queue, rx_buffer, 0, 0);   /* 整帧入队 */
        }
        /* 不完整/校验失败就静默丢弃 */

        HAL_UARTEx_ReceiveToIdle_IT(&huart1, rx_buffer, 5);      /* 重新收下一帧 */
    }
}
#endif /* IS_MASTER_BOARD */