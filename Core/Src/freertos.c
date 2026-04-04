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

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "Self_CAN.h"
#include "Pid.h"
#include "UART.h"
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

/* USER CODE END Variables */
osThreadId defaultTaskHandle;
osThreadId M3508_TransmitHandle;
osThreadId PID_CalculateHandle;
osThreadId UART_TransmitHandle;

/* Private function prototypes -----------------------------------------------*/
/* USER CODE BEGIN FunctionPrototypes */

/* USER CODE END FunctionPrototypes */

void StartDefaultTask(void const * argument);
void StartM3508_Transmit(void const * argument);
void StartPID_Calculate(void const * argument);
void StartUART_Transmit(void const * argument);

void MX_FREERTOS_Init(void); /* (MISRA C 2004 rule 8.1) */

/* GetIdleTaskMemory prototype (linked to static allocation support) */
void vApplicationGetIdleTaskMemory( StaticTask_t **ppxIdleTaskTCBBuffer, StackType_t **ppxIdleTaskStackBuffer, uint32_t *pulIdleTaskStackSize );

/* USER CODE BEGIN GET_IDLE_TASK_MEMORY */
static StaticTask_t xIdleTaskTCBBuffer;
static StackType_t xIdleStack[configMINIMAL_STACK_SIZE];

void vApplicationGetIdleTaskMemory( StaticTask_t **ppxIdleTaskTCBBuffer, StackType_t **ppxIdleTaskStackBuffer, uint32_t *pulIdleTaskStackSize )
{
  *ppxIdleTaskTCBBuffer = &xIdleTaskTCBBuffer;
  *ppxIdleTaskStackBuffer = &xIdleStack[0];
  *pulIdleTaskStackSize = configMINIMAL_STACK_SIZE;
  /* place for user code */
}
/* USER CODE END GET_IDLE_TASK_MEMORY */

/**
  * @brief  FreeRTOS initialization
  * @param  None
  * @retval None
  */
void MX_FREERTOS_Init(void) {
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
  /* add queues, ... */
  /* USER CODE END RTOS_QUEUES */

  /* Create the thread(s) */
  /* definition and creation of defaultTask */
  osThreadDef(defaultTask, StartDefaultTask, osPriorityNormal, 0, 128);
  defaultTaskHandle = osThreadCreate(osThread(defaultTask), NULL);

  /* definition and creation of M3508_Transmit */
  osThreadDef(M3508_Transmit, StartM3508_Transmit, osPriorityIdle, 0, 128);
  M3508_TransmitHandle = osThreadCreate(osThread(M3508_Transmit), NULL);

  /* definition and creation of PID_Calculate */
  osThreadDef(PID_Calculate, StartPID_Calculate, osPriorityIdle, 0, 128);
  PID_CalculateHandle = osThreadCreate(osThread(PID_Calculate), NULL);

  /* definition and creation of UART_Transmit */
  osThreadDef(UART_Transmit, StartUART_Transmit, osPriorityIdle, 0, 128);
  UART_TransmitHandle = osThreadCreate(osThread(UART_Transmit), NULL);

  /* USER CODE BEGIN RTOS_THREADS */
  /* add threads, ... */
  /* USER CODE END RTOS_THREADS */

}

/* USER CODE BEGIN Header_StartDefaultTask */
/**
  * @brief  Function implementing the defaultTask thread.
  * @param  argument: Not used
  * @retval None
  */
/* USER CODE END Header_StartDefaultTask */
void StartDefaultTask(void const * argument)
{
  /* USER CODE BEGIN StartDefaultTask */
  /* Infinite loop */
  for(;;)
  {
    osDelay(1000);
  }
  /* USER CODE END StartDefaultTask */
}

/* USER CODE BEGIN Header_StartM3508_Transmit */
/**
* @brief Function implementing the M3508_Transmit thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_StartM3508_Transmit */
void StartM3508_Transmit(void const * argument)
{
  /* USER CODE BEGIN StartM3508_Transmit */
  /* Infinite loop */
  for(;;)
  {
    M3508_Can_send_data_1(&hcan1, M3508_Speed_Transmit1.speed1, M3508_Speed_Transmit1.speed2, 
                                   M3508_Speed_Transmit1.speed3, M3508_Speed_Transmit1.speed4);
    osDelay(1);
  }
  /* USER CODE END StartM3508_Transmit */
}

/* USER CODE BEGIN Header_StartPID_Calculate */
/**
* @brief Function implementing the PID_Calculate thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_StartPID_Calculate */
void StartPID_Calculate(void const * argument)
{
  /* USER CODE BEGIN StartPID_Calculate */
  /* Infinite loop */
  for(;;)
  {
    M3508_Speed_Transmit1.speed1 = PID_Speed(M3508_Target_Speed1.speed1, M3508_1_Data.speed, 1.0f, 0.05f, 0.3f);
    osDelay(1);
  }
  /* USER CODE END StartPID_Calculate */
}

/* USER CODE BEGIN Header_StartUART_Transmit */
/**
* @brief Function implementing the UART_Transmit thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_StartUART_Transmit */
void StartUART_Transmit(void const * argument)
{
  /* USER CODE BEGIN StartUART_Transmit */
  /* Infinite loop */
  for(;;)
  {
    UART_Transmit_Motor_Data(M3508_1_Data.angle, M3508_1_Data.speed, M3508_Target_Speed1.speed1,
                             0, 0, 0, 0);
    osDelay(10);
  }
  /* USER CODE END StartUART_Transmit */
}

/* Private application code --------------------------------------------------*/
/* USER CODE BEGIN Application */

/* USER CODE END Application */
