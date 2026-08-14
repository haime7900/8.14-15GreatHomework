#ifndef PROTOCOL_H
#define PROTOCOL_H

#include "cmsis_os.h"
#include "can.h"
#include "main.h"
/* 公共区：消息身份，跟角色无关 */
#define CMD_ID     0x100U   /* 主板→从板，呼吸灯指令 */
#define FLOAT_ID   0x200U   /* 从板→主板，呼吸亮度 */
#define BEEP_ID    0x123U   /* CANable→两块板，蜂鸣器 */

/* CAN 总线消息：中断收一帧，整包入队 */
typedef struct {
    uint32_t id;        /* 标准/扩展 ID */
    uint8_t  data[8];   /* 最多 8 字节数据 */
} CanMsg_t;

/* 呼吸灯命令：从串口或 CAN 解析出来 */
typedef struct {
    uint8_t  on_off;    /* 1 开 / 0 关 */
    uint16_t period_ms; /* 周期，单位 ms */
} BreathCmd_t;
/* protocol.h */
extern osMessageQueueId_t can_rx_queue;
extern osMessageQueueId_t breath_cmd_queue;
extern osMessageQueueId_t beep_queue;
#if defined(IS_MASTER_BOARD)
extern osMessageQueueId_t uart_rx_queue;
extern osMessageQueueId_t vofa_tx_queue;
#endif
/* 角色区：只决定"我发什么噪声、我收哪个业务 ID" */
#if defined(IS_MASTER_BOARD)
  #define NOISE_ID        0x012U
  #define NOISE_IDE       CAN_ID_STD
  #define RX_BUSINESS_ID  FLOAT_ID
#elif defined(IS_SLAVE_BOARD)
  #define NOISE_ID        0x02010101U
  #define NOISE_IDE       CAN_ID_EXT
  #define RX_BUSINESS_ID  CMD_ID
#else
  #error "请定义 IS_MASTER_BOARD 或 IS_SLAVE_BOARD"
#endif

#endif /* PROTOCOL_H */
