/* USER CODE BEGIN Header */

/**

  ******************************************************************************

  * File Name          : app_freertos.c

  * Description        : Code for freertos applications

  ******************************************************************************

  * @attention

  *

  * Copyright (c) 2023 STMicroelectronics.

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

#include "app_freertos.h"


/* Private includes ----------------------------------------------------------*/

/* USER CODE BEGIN Includes */


/* USER CODE END Includes */


/* Private typedef -----------------------------------------------------------*/

/* USER CODE BEGIN PTD */


/* USER CODE END PTD */


/* Private define ------------------------------------------------------------*/

/* USER CODE BEGIN PD */


/** This define controls whether the example code uses a mutex to protect printf.

  * Set it to 0 to observe the behaviour without mutex.

  * Set it to 1 to protect access to printf. */

#define EXAMPLE_USES_MUTEX 1

/* USER CODE END PD */


/* Private macro -------------------------------------------------------------*/

/* USER CODE BEGIN PM */


/* USER CODE END PM */


/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN Variables */


/* USER CODE END Variables */

/* Definitions for Thread1 */

osThreadId_t Thread1Handle;

const osThreadAttr_t Thread1_attributes = {

  .name = "Thread1",

  .priority = (osPriority_t) osPriorityNormal,

  .stack_size = 256 * 4

};

/* Definitions for Thread2 */

osThreadId_t Thread2Handle;

const osThreadAttr_t Thread2_attributes = {

  .name = "Thread2",

  .priority = (osPriority_t) osPriorityNormal,

  .stack_size = 256 * 4

};

/* Definitions for myTask03 */

osThreadId_t myTask03Handle;

const osThreadAttr_t myTask03_attributes = {

  .name = "myTask03",

  .priority = (osPriority_t) osPriorityNormal,

  .stack_size = 128 * 4

};

/* Definitions for myTask04 */

osThreadId_t myTask04Handle;

const osThreadAttr_t myTask04_attributes = {

  .name = "myTask04",

  .priority = (osPriority_t) osPriorityNormal,

  .stack_size = 128 * 4

};

/* Definitions for Mutex */

osMutexId_t MutexHandle;

const osMutexAttr_t Mutex_attributes = {

  .name = "Mutex"

};

/* Definitions for from3to4 */

osMessageQueueId_t from3to4Handle;

const osMessageQueueAttr_t from3to4_attributes = {

  .name = "from3to4"

};


/* Private function prototypes -----------------------------------------------*/

/* USER CODE BEGIN FunctionPrototypes */


/* USER CODE END FunctionPrototypes */


/**

  * @brief  FreeRTOS initialization

  * @param  None

  * @retval None

  */

void MX_FREERTOS_Init(void) {

  /* USER CODE BEGIN Init */


  /* USER CODE END Init */

  /* creation of Mutex */

  MutexHandle = osMutexNew(&Mutex_attributes);


  /* USER CODE BEGIN RTOS_MUTEX */

  if(MutexHandle == NULL)

  {

    Error_Handler();

  }

  /* USER CODE END RTOS_MUTEX */


  /* USER CODE BEGIN RTOS_SEMAPHORES */

  /* add semaphores, ... */

  /* USER CODE END RTOS_SEMAPHORES */


  /* USER CODE BEGIN RTOS_TIMERS */

  /* start timers, add new ones, ... */

  /* USER CODE END RTOS_TIMERS */

  /* creation of from3to4 */

  from3to4Handle = osMessageQueueNew (16, sizeof(uint16_t), &from3to4_attributes);


  /* USER CODE BEGIN RTOS_QUEUES */

  /* add queues, ... */

  /* USER CODE END RTOS_QUEUES */

  /* creation of Thread1 */

  Thread1Handle = osThreadNew(Thread1_Entry, NULL, &Thread1_attributes);


  /* creation of Thread2 */

  Thread2Handle = osThreadNew(Thread2_Entry, NULL, &Thread2_attributes);


  /* creation of myTask03 */

  myTask03Handle = osThreadNew(StartTask03, NULL, &myTask03_attributes);


  /* creation of myTask04 */

  myTask04Handle = osThreadNew(StartTask04, NULL, &myTask04_attributes);


  /* USER CODE BEGIN RTOS_THREADS */

  if((Thread1Handle == NULL)||(Thread2Handle == NULL))

  {

    Error_Handler();

  }

  /* USER CODE END RTOS_THREADS */


  /* USER CODE BEGIN RTOS_EVENTS */

  /* add events, ... */

  /* USER CODE END RTOS_EVENTS */


}

/* USER CODE BEGIN Header_Thread1_Entry */

/**

  * @brief Function implementing the Thread1 thread.

  * @param argument: Not used

  * @retval None

  */

/* USER CODE END Header_Thread1_Entry */

void Thread1_Entry(void *argument)

{

  /* USER CODE BEGIN Thread1 */

  uint16_t i;

  /* Infinite loop */

  for(i = 0; i < 10; ++i)

  {

    #if EXAMPLE_USES_MUTEX

      osMutexAcquire(MutexHandle, osWaitForever);

      printf ("Thread1: Mutex Acquired!\r\n");

    #endif


    printf("Thread1 : This is message number %u\r\n", i+1);


    #if EXAMPLE_USES_MUTEX

      printf ("Thread1: Mutex Released!\r\n");

      osMutexRelease(MutexHandle);

    #endif


    HAL_GPIO_TogglePin(LED_GREEN_GPIO_Port, LED_GREEN_Pin);

    osDelay(200);

  }


  while(1)

  {

    HAL_GPIO_TogglePin(LED_GREEN_GPIO_Port, LED_GREEN_Pin);

    osDelay(200);

  }

  /* USER CODE END Thread1 */

}


/* USER CODE BEGIN Header_Thread2_Entry */

/**

  * @brief Function implementing the Thread2 thread.

  * @param argument: Not used

  * @retval None

  */

/* USER CODE END Header_Thread2_Entry */

void Thread2_Entry(void *argument)

{

  /* USER CODE BEGIN Thread2 */

  uint16_t i;


  /* Infinite loop */

  for(i = 0; i < 10; ++i)

  {

    #if EXAMPLE_USES_MUTEX

      osMutexAcquire(MutexHandle, osWaitForever);

      printf ("Thread2: Mutex Acquired!\r\n");

    #endif


    printf("Thread2 : This is message number %u\r\n", i+1);


    #if EXAMPLE_USES_MUTEX

      printf ("Thread2: Mutex Released!\r\n");

      osMutexRelease(MutexHandle);

    #endif


    HAL_GPIO_TogglePin(LED_GREEN_GPIO_Port, LED_GREEN_Pin);

    osDelay(200);

  }


  while(1)

  {

    HAL_GPIO_TogglePin(LED_GREEN_GPIO_Port, LED_GREEN_Pin);

    osDelay(600);

  }

  /* USER CODE END Thread2 */

}


/* USER CODE BEGIN Header_StartTask03 */

/**

* @brief Function implementing the myTask03 thread.

* @param argument: Not used

* @retval None

*/

/* USER CODE END Header_StartTask03 */

void StartTask03(void *argument)

{


  /* USER CODE BEGIN myTask03 */

	uint16_t i = 0;

  /* Infinite loop */


  for(;;)

  {

	i+=1;

	osMessageQueuePut(from3to4Handle, &i, 0, 100);

	i+=1;

	osMessageQueuePut(from3to4Handle, &i, 0, 100);

    osDelay(1000);

  }

  /* USER CODE END myTask03 */

}


/* USER CODE BEGIN Header_StartTask04 */

/**

* @brief Function implementing the myTask04 thread.

* @param argument: Not used

* @retval None

*/

/* USER CODE END Header_StartTask04 */

void StartTask04(void *argument)

{


  /* USER CODE BEGIN myTask04 */

	uint16_t y;

  /* Infinite loop */

  for(;;)

  {

	if(osMessageQueueGet(from3to4Handle, &y, 0, 100) == osOK){


		osMutexAcquire(MutexHandle, osWaitForever);


		printf("Task4 %u\r\n", y);


		osMutexRelease(MutexHandle);

	}

    osDelay(1);

  }

  /* USER CODE END myTask04 */

}


/* Private application code --------------------------------------------------*/

/* USER CODE BEGIN Application */


/* USER CODE END Application */
