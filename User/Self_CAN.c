
#include "main.h"
#include "Self_CAN.h"

struct Struct_CAN_Manage_Object CAN1_Manage_Object = {0};
struct Struct_CAN_Manage_Object CAN2_Manage_Object = {0};
struct Struct_CAN_Motor_Speed M3508_Speed_Transmit1 = {0};
struct Struct_CAN_Motor_Speed GM6020_Speed_Transmit1 = {0};
struct Motor_Receive_Data M3508_1_Data = {0};
struct Motor_Receive_Data GM6020_1_Data = {0};

uint8_t CAN1_0x1ff_Tx_Data[8] = {0};
uint8_t CAN1_0x200_Tx_Data[8] = {0};
uint8_t CAN1_0x2ff_Tx_Data[8] = {0};
uint8_t CAN2_0x1ff_Tx_Data[8] = {0};
uint8_t CAN2_0x200_Tx_Data[8] = {0};
uint8_t CAN2_0x2ff_Tx_Data[8] = {0};
uint8_t CAN1_0x220_Tx_Data[8] = {0};

//初始化CAN
void CAN_Init(CAN_HandleTypeDef *hcan,CAN_Call_Back Callback_Function)
{
  HAL_CAN_Start(hcan);
  __HAL_CAN_ENABLE_IT(hcan, CAN_IT_RX_FIFO0_MSG_PENDING);


  if(hcan->Instance == CAN1)
  {
    CAN1_Manage_Object.CAN_Handler = hcan;
    CAN1_Manage_Object.Callback_Function = Callback_Function;
  }
  else if(hcan->Instance == CAN2)
  {
    CAN2_Manage_Object.CAN_Handler = hcan;
    CAN2_Manage_Object.Callback_Function = Callback_Function;
  }
}

void CAN_Feilter_Mask_Config(CAN_HandleTypeDef *hcan, uint32_t Filter_ID, uint32_t Filter_Mask, uint32_t Filter_FIFO)
{
        CAN_FilterTypeDef can_filter_init_structure = {0};

        if(hcan == NULL)
        {
            return;
        }
        if((Filter_FIFO != CAN_FILTER_FIFO0) && (Filter_FIFO != CAN_FILTER_FIFO1))
        {
            return;
        }
        if((Filter_ID > 0x7FFU) || (Filter_Mask > 0x7FFU))
        {
            return;
        }

        // 标准帧: 11bit ID 放在 32bit 过滤器高 16bit 的 [15:5]
        can_filter_init_structure.FilterIdHigh = (uint16_t)((Filter_ID & 0x7FFU) << 5);
        can_filter_init_structure.FilterIdLow = 0x0000;
        can_filter_init_structure.FilterMaskIdHigh = (uint16_t)((Filter_Mask & 0x7FFU) << 5);
        can_filter_init_structure.FilterMaskIdLow = 0x0000;

        can_filter_init_structure.FilterBank = (hcan->Instance == CAN1) ? 0U : 14U;
        can_filter_init_structure.FilterMode = CAN_FILTERMODE_IDMASK;
        can_filter_init_structure.FilterScale = CAN_FILTERSCALE_32BIT;
        can_filter_init_structure.FilterActivation = ENABLE;
        can_filter_init_structure.SlaveStartFilterBank = 14;
        can_filter_init_structure.FilterFIFOAssignment = Filter_FIFO;

        (void)HAL_CAN_ConfigFilter(hcan, &can_filter_init_structure);
}

//发送CAN数据
uint8_t M3508_Can_send_data_1(CAN_HandleTypeDef *hcan,
                              int16_t Torque1, int16_t Torque2, int16_t Torque3, int16_t Torque4)
{
    //检查输入参数
    if(hcan == NULL)
    {
        return HAL_ERROR;
    }
    //检查电流范围
    if(Can_send_data_Check(Torque1) != HAL_OK){return HAL_ERROR;}
    if(Can_send_data_Check(Torque2) != HAL_OK){return HAL_ERROR;}
    if(Can_send_data_Check(Torque3) != HAL_OK){return HAL_ERROR;}
    if(Can_send_data_Check(Torque4) != HAL_OK){return HAL_ERROR;}
    //定义数组并填充数据
    uint8_t Tx_Data[8] = {0};
	Tx_Data[0] = (uint8_t)(Torque1 >> 8 & 0xFF);
	Tx_Data[1] = (uint8_t)(Torque1 & 0xFF);
	Tx_Data[2] = (uint8_t)(Torque2 >> 8 & 0xFF);
	Tx_Data[3] = (uint8_t)(Torque2 & 0xFF);
	Tx_Data[4] = (uint8_t)(Torque3 >> 8 & 0xFF);
	Tx_Data[5] = (uint8_t)(Torque3 & 0xFF);
	Tx_Data[6] = (uint8_t)(Torque4 >> 8 & 0xFF);
	Tx_Data[7] = (uint8_t)(Torque4 & 0xFF);
	return (Can_send_data(hcan, 0x200, Tx_Data, 8));
}

uint8_t GM6020_Can_send_data_1(CAN_HandleTypeDef *hcan,
                               int16_t Torque1, int16_t Torque2, int16_t Torque3, int16_t Torque4)
{
    //检查输入参数
    if(hcan == NULL)
    {
        return HAL_ERROR;
    }

    //检查电流范围
    if(Can_send_data_Check_Volt(Torque1) != HAL_OK){return HAL_ERROR;}
    if(Can_send_data_Check_Volt(Torque2) != HAL_OK){return HAL_ERROR;}
    if(Can_send_data_Check_Volt(Torque3) != HAL_OK){return HAL_ERROR;}
    if(Can_send_data_Check_Volt(Torque4) != HAL_OK){return HAL_ERROR;}

    //定义数组并填充数据
    uint8_t Tx_Data[8] = {0};
    Tx_Data[0] = (uint8_t)(Torque1 >> 8 & 0xFF);
    Tx_Data[1] = (uint8_t)(Torque1 & 0xFF);
    Tx_Data[2] = (uint8_t)(Torque2 >> 8 & 0xFF);
    Tx_Data[3] = (uint8_t)(Torque2 & 0xFF);
    Tx_Data[4] = (uint8_t)(Torque3 >> 8 & 0xFF);
    Tx_Data[5] = (uint8_t)(Torque3 & 0xFF);
    Tx_Data[6] = (uint8_t)(Torque4 >> 8 & 0xFF);
    Tx_Data[7] = (uint8_t)(Torque4 & 0xFF);
    return (Can_send_data(hcan, 0x1FF, Tx_Data, 8));
}

uint8_t Can_send_data(CAN_HandleTypeDef *hcan, uint16_t ID, uint8_t *data, uint8_t len)
{
  if((hcan == NULL) || (data == NULL) || (len > 8U))
  {
    return HAL_ERROR;
  }

  if (HAL_CAN_GetTxMailboxesFreeLevel(hcan) == 0U) 
  {
	return HAL_BUSY;
  }
  
  CAN_TxHeaderTypeDef TxHeader = {0};
  TxHeader.StdId = ID;
  TxHeader.ExtId = 0;
  TxHeader.IDE = CAN_ID_STD;
  TxHeader.RTR = CAN_RTR_DATA;
  TxHeader.DLC = len;
  TxHeader.TransmitGlobalTime = DISABLE;

  uint32_t used_mailbox;

  return (uint8_t)HAL_CAN_AddTxMessage(hcan, &TxHeader, data, &used_mailbox);
}

uint8_t Can_send_data_Check(int16_t Torque)
{
    if(Torque > 16384 || Torque < -16384)
    {
        return HAL_ERROR;
    }
    return HAL_OK;
}

uint8_t Can_send_data_Check_Volt(int16_t Torque)
{
    if(Torque > 25000 || Torque < -25000)
    {
        return HAL_ERROR;
    }
    return HAL_OK;
}

//接受CAN数据回调函数
void HAL_CAN_RxFifo0MsgPendingCallback(CAN_HandleTypeDef *hcan)
{
    static struct Struct_CAN_Rx_Buffer CAN_Rx_Buffer;
    if(hcan->Instance == CAN1)
    {
        HAL_CAN_GetRxMessage(hcan, CAN_RX_FIFO0, &CAN_Rx_Buffer.Header, CAN_Rx_Buffer.Data);
        if(CAN1_Manage_Object.Callback_Function != NULL)
        {
            CAN1_Manage_Object.Callback_Function(&CAN_Rx_Buffer);
        }
    }
    if(hcan->Instance == CAN2)
    {
        HAL_CAN_GetRxMessage(hcan, CAN_RX_FIFO0, &CAN_Rx_Buffer.Header, CAN_Rx_Buffer.Data);
        if(CAN2_Manage_Object.Callback_Function != NULL)
        {
            CAN2_Manage_Object.Callback_Function(&CAN_Rx_Buffer);
        }
    }
}

void HAL_CAN_RxFifo1MsgPendingCallback(CAN_HandleTypeDef *hcan)
{
    static struct Struct_CAN_Rx_Buffer CAN_Rx_Buffer;
    if(hcan->Instance == CAN1)
    {
        HAL_CAN_GetRxMessage(hcan, CAN_RX_FIFO1, &CAN_Rx_Buffer.Header, CAN_Rx_Buffer.Data);
        if(CAN1_Manage_Object.Callback_Function != NULL)
        {
            CAN1_Manage_Object.Callback_Function(&CAN_Rx_Buffer);
        }
    }
    if(hcan->Instance == CAN2)
    {
        HAL_CAN_GetRxMessage(hcan, CAN_RX_FIFO1, &CAN_Rx_Buffer.Header, CAN_Rx_Buffer.Data);
        if(CAN2_Manage_Object.Callback_Function != NULL)
        {
            CAN2_Manage_Object.Callback_Function(&CAN_Rx_Buffer);
        }
    }
}

//回调函数处理数据
void NULL_Call_Back(struct Struct_CAN_Rx_Buffer *CAN_Rx_Buffer)
{
    //空回调函数，方便不接收时初始化
}

void Dispose_CAN_Call_Back_Data(struct Struct_CAN_Rx_Buffer *CAN_Rx_Buffer, struct Motor_Receive_Data *Motor_Data)
{
    int16_t a = 0;
	
    a = (CAN_Rx_Buffer->Data[0] << 8) | CAN_Rx_Buffer->Data[1];
    Motor_Data->angle = a;
    a = (CAN_Rx_Buffer->Data[2] << 8) | CAN_Rx_Buffer->Data[3];
    Motor_Data->speed = a;
    a = (CAN_Rx_Buffer->Data[4] << 8) | CAN_Rx_Buffer->Data[5];
    Motor_Data->current = a;
    Motor_Data->temperature = CAN_Rx_Buffer->Data[6];
    Motor_Data->Error = CAN_Rx_Buffer->Data[7];    
}

void Dispose_CAN_Call_Back(struct Struct_CAN_Rx_Buffer *CAN_Rx_Buffer)
{
    if(CAN_Rx_Buffer->Header.StdId == 0x201)
    {
        Dispose_CAN_Call_Back_Data(CAN_Rx_Buffer, &M3508_1_Data);
    }
    if(CAN_Rx_Buffer->Header.StdId == 0x205)
    {
        Dispose_CAN_Call_Back_Data(CAN_Rx_Buffer, &GM6020_1_Data);
    }
}
