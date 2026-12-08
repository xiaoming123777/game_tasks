/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  *                   This file contains the common defines of the application.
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

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __MAIN_H
#define __MAIN_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "stm32f1xx_hal.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/* Exported types ------------------------------------------------------------*/
/* USER CODE BEGIN ET */

/* USER CODE END ET */

/* Exported constants --------------------------------------------------------*/
/* USER CODE BEGIN EC */

/* USER CODE END EC */

/* Exported macro ------------------------------------------------------------*/
/* USER CODE BEGIN EM */

/* USER CODE END EM */

/* Exported functions prototypes ---------------------------------------------*/
void Error_Handler(void);

/* USER CODE BEGIN EFP */

/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/
/* 引脚名和扩展板丝印一一对应，将来换板只改这一段 */
#define LED_Pin GPIO_PIN_13
#define LED_GPIO_Port GPIOC

#define SR04_TRIG_Pin GPIO_PIN_4
#define SR04_TRIG_GPIO_Port GPIOA
#define SR04_ECHO_Pin GPIO_PIN_5
#define SR04_ECHO_GPIO_Port GPIOA

#define TRACE_X1_Pin GPIO_PIN_0
#define TRACE_X1_GPIO_Port GPIOB
#define TRACE_X2_Pin GPIO_PIN_1
#define TRACE_X2_GPIO_Port GPIOB
#define TRACE_X3_Pin GPIO_PIN_10
#define TRACE_X3_GPIO_Port GPIOB
#define TRACE_X4_Pin GPIO_PIN_11
#define TRACE_X4_GPIO_Port GPIOB

#define AVOID_L_Pin GPIO_PIN_12
#define AVOID_L_GPIO_Port GPIOB
#define AVOID_R_Pin GPIO_PIN_13
#define AVOID_R_GPIO_Port GPIOB

#define OLED_SCL_Pin GPIO_PIN_11
#define OLED_SCL_GPIO_Port GPIOA
#define OLED_SDA_Pin GPIO_PIN_12
#define OLED_SDA_GPIO_Port GPIOA

#define AIN1_Pin GPIO_PIN_5
#define AIN1_GPIO_Port GPIOB
#define AIN2_Pin GPIO_PIN_6
#define AIN2_GPIO_Port GPIOB
#define BIN1_Pin GPIO_PIN_7
#define BIN1_GPIO_Port GPIOB
#define BIN2_Pin GPIO_PIN_8
#define BIN2_GPIO_Port GPIOB

/* USER CODE BEGIN Private defines */
/* 调车参数集中在这里，现场改一个数就行 */
#define CAR_PWM_MAX        7199U   /* TIM3 的 ARR，占空比满量程 */

#define TRACE_SPEED_L      2500    /* 循迹直行：左轮 */
#define TRACE_SPEED_R      2400    /* 循迹直行：右轮 */
#define TRACE_SPIN_SPEED   1800    /* 循迹找线时的原地转速度 */

#define AVOID_STOP_DIST    30U     /* 前方小于 30cm 判为障碍 */
#define AVOID_SLOW_L       2100    /* 绕障之后的低速 */
#define AVOID_SLOW_R       2000
/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
