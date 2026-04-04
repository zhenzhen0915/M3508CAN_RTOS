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
osThreadId UART_TransmitHandle;
osThreadId myTask03Handle;

/* Private function prototypes -----------------------------------------------*/
/* USER CODE BEGIN FunctionPrototypes */

/* USER CODE END FunctionPrototypes */

void StartDefaultTask(void const * argument);
void StartUART_Transmit(void const * argument);
void Start6020_Pid_Transmit(void const * argument);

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

  /* definition and creation of UART_Transmit */
  osThreadDef(UART_Transmit, StartUART_Transmit, osPriorityIdle, 0, 128);
  UART_TransmitHandle = osThreadCreate(osThread(UART_Transmit), NULL);

  /* definition and creation of myTask03 */
  osThreadDef(myTask03, Start6020_Pid_Transmit, osPriorityIdle, 0, 128);
  myTask03Handle = osThreadCreate(osThread(myTask03), NULL);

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
                             GM6020_1_Data.angle, GM6020_Target_Angle1.angle1, GM6020_1_Data.speed ,
							 GM6020_Target_Speed1.speed1);
    osDelay(10);
  }
  /* USER CODE END StartUART_Transmit */
}

/* USER CODE BEGIN Header_Start6020_Pid_Transmit */
/**
* @brief Function implementing the myTask03 thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_Start6020_Pid_Transmit */
void Start6020_Pid_Transmit(void const * argument)
{
  /* USER CODE BEGIN Start6020_Pid_Transmit */
  /* Infinite loop */
  for(;;)
  {
	GM6020_Target_Angle1.angle1 = M3508_1_Data.angle;
	GM6020_Target_Speed1.speed1	  = PID_Angle(GM6020_Target_Angle1.angle1, GM6020_1_Data.angle, 2.0f, 0.05f, 0.0025f);
    GM6020_Speed_Transmit1.speed1 = PID_Speed(GM6020_Target_Speed1.speed1, GM6020_1_Data.speed, 45.0f, 0.0f, 2.0f);
    GM6020_Can_send_data_1(&hcan1, GM6020_Speed_Transmit1.speed1, 0, 0, 0);
    osDelay(1);
  }
  /* USER CODE END Start6020_Pid_Transmit */
}

/* Private application code --------------------------------------------------*/
/* USER CODE BEGIN Application */

/* USER CODE END Application */
