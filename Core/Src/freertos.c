/* USER CODE BEGIN Header */
/**
 * @brief   : Module 7C - PWM Servo Sweep with FreeRTOS Task
 * @course  : STM32 Professional - Altrobyte Automation
 * @author  : Pawan Meena
 * @company : Altrobyte Automation Pvt Ltd
 */
/* USER CODE END Header */

#include "FreeRTOS.h"
#include "task.h"
#include "main.h"
#include "cmsis_os.h"

/* USER CODE BEGIN Includes */
#include <stdio.h>
/* USER CODE END Includes */

/* USER CODE BEGIN Variables */
extern TIM_HandleTypeDef htim1;
/* USER CODE END Variables */

/* USER CODE BEGIN FunctionPrototypes */
void StartServoTask(void const * argument);
void StartPrintTask(void const * argument);
/* USER CODE END FunctionPrototypes */

void vApplicationGetIdleTaskMemory(StaticTask_t **ppxIdleTaskTCBBuffer,
                                   StackType_t  **ppxIdleTaskStackBuffer,
                                   uint32_t      *pulIdleTaskStackSize)
{
    static StaticTask_t xIdleTaskTCBBuffer;
    static StackType_t  xIdleStack[configMINIMAL_STACK_SIZE];
    *ppxIdleTaskTCBBuffer   = &xIdleTaskTCBBuffer;
    *ppxIdleTaskStackBuffer = &xIdleStack[0];
    *pulIdleTaskStackSize   = configMINIMAL_STACK_SIZE;
}

/* USER CODE BEGIN Application */

/* ================================================================
 * SERVO TASK - sweeps servo 0 to 180 to 0 degrees continuously
 * 5 degree steps, 50ms per step
 * One full sweep = 36 steps x 50ms = 1.8 seconds
 * vTaskDelay releases CPU between every step
 * ================================================================ */
void StartServoTask(void const * argument)
{
    printf("[SERVO_TASK] Started. Sweeping 0-180-0 degrees.\r\n");

    int16_t angle = 0;
    int8_t  step  = 5;

    for (;;)
    {
        /* Map angle (0-180) to pulse width (500-2500 us)
         * pulse = 500 + (angle * 2000) / 180              */
        uint32_t pulse = 500 + ((uint32_t)angle * 2000) / 180;

        /* Write pulse width to TIM1 CCR1 register */
        __HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_1, pulse);

        /* Move to next angle */
        angle += step;

        /* Reverse direction at limits */
        if (angle >= 180) { angle = 180; step = -5; }
        if (angle <= 0)   { angle = 0;   step =  5; }

        /* 50ms per step - CPU free for PrintTask */
        vTaskDelay(pdMS_TO_TICKS(50));
    }
}

/* ================================================================
 * PRINT TASK - prints servo status every 500ms
 * Runs independently of ServoTask
 * ================================================================ */
void StartPrintTask(void const * argument)
{
    printf("[PRINT_TASK] Started. Printing status every 500ms.\r\n");

    for (;;)
    {
        uint32_t pulse = __HAL_TIM_GET_COMPARE(&htim1, TIM_CHANNEL_1);
        uint32_t angle = (pulse - 500) * 180 / 2000;

        printf("[PRINT_TASK] Pulse: %4luus | Angle: %3lu deg\r\n",
               pulse, angle);

        vTaskDelay(pdMS_TO_TICKS(500));
    }
}

/* USER CODE END Application */
