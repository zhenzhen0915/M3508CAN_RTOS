
#ifndef DRV_CAN_H
#define DRV_CAN_H

#include "stm32f4xx_hal.h"

/*初始化设置*/
// 滤波器编号
#define CAN_FILTER(x) ((x) << 3)
// 接收队列
#define CAN_FIFO_0 (0 << 2)
#define CAN_FIFO_1 (1 << 2)
//标准帧或扩展帧
#define CAN_STDID (0 << 1)
#define CAN_EXTID (1 << 1)
// 数据帧或遥控帧
#define CAN_DATA_TYPE (0 << 0)
#define CAN_REMOTE_TYPE (1 << 0)


/*前置声明*/
struct Struct_CAN_Rx_Buffer
{
    CAN_RxHeaderTypeDef Header;
    uint8_t Data[8];
};

/*函数指针定义*/
typedef void (*CAN_Call_Back)(struct Struct_CAN_Rx_Buffer *);


/*结构体定义*/
struct Struct_CAN_Manage_Object
{
    CAN_HandleTypeDef *CAN_Handler;
    CAN_Call_Back Callback_Function;
};

struct Motor_Receive_Data
{
    int16_t	angle;
    int16_t speed;
    int16_t current;
    uint8_t temperature;
    uint8_t Error;
};

struct Struct_CAN_Motor_Speed
{
    int16_t speed1;
    int16_t speed2;
    int16_t speed3;
    int16_t speed4;
};

/*初始化结构体*/
extern CAN_HandleTypeDef hcan1;
extern CAN_HandleTypeDef hcan2;

extern struct Struct_CAN_Manage_Object CAN1_Manage_Object;
extern struct Struct_CAN_Manage_Object CAN2_Manage_Object;

extern uint8_t CAN1_0x220_Tx_Data[];

extern struct Struct_CAN_Motor_Speed M3508_Speed_Transmit1;
extern struct Struct_CAN_Motor_Speed GM6020_Speed_Transmit1;
extern struct Motor_Receive_Data M3508_1_Data;
extern struct Motor_Receive_Data GM6020_1_Data;

/*函数声明*/
void CAN_Init(CAN_HandleTypeDef *hcan, CAN_Call_Back Callback_Function);    //初始化函数
void CAN_Feilter_Mask_Config(CAN_HandleTypeDef *hcan, uint32_t Filter_ID, uint32_t Filter_Mask, uint32_t Filter_FIFO);

uint8_t Can_send_data(CAN_HandleTypeDef *hcan, uint16_t ID, uint8_t *data, uint8_t len);
uint8_t M3508_Can_send_data_1(CAN_HandleTypeDef *hcan,
                              int16_t Torque1, int16_t Torque2, int16_t Torque3, int16_t Torque4);
uint8_t GM6020_Can_send_data_1(CAN_HandleTypeDef *hcan,
                               int16_t Torque1, int16_t Torque2, int16_t Torque3, int16_t Torque4);
uint8_t Can_send_data_Check(int16_t Torque);
uint8_t Can_send_data_Check_Volt(int16_t Torque);

void HAL_CAN_RxFifo0MsgPendingCallback(CAN_HandleTypeDef *hcan);
void HAL_CAN_RxFifo1MsgPendingCallback(CAN_HandleTypeDef *hcan);

void Dispose_CAN_Call_Back(struct Struct_CAN_Rx_Buffer *CAN_Rx_Buffer);

void NULL_Call_Back(struct Struct_CAN_Rx_Buffer *CAN_Rx_Buffer);
void Dispose_CAN_Call_Back_Data(struct Struct_CAN_Rx_Buffer *CAN_Rx_Buffer, struct Motor_Receive_Data *Motor_Data);
void Dispose_CAN_Call_Back(struct Struct_CAN_Rx_Buffer *CAN_Rx_Buffer);
	

#endif
