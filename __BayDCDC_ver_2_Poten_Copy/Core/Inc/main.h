/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  *                   This file contains the common defines of the application.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2025 STMicroelectronics.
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
#include "stm32g4xx_hal.h"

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
#define Din_enable_Pin GPIO_PIN_13
#define Din_enable_GPIO_Port GPIOC
#define Din_charge_discharge_Pin GPIO_PIN_14
#define Din_charge_discharge_GPIO_Port GPIOC
#define Ain_V_bus_Pin GPIO_PIN_2
#define Ain_V_bus_GPIO_Port GPIOC
#define Ain_V_bat_Pin GPIO_PIN_3
#define Ain_V_bat_GPIO_Port GPIOC
#define Ain_I_coil_Pin GPIO_PIN_0
#define Ain_I_coil_GPIO_Port GPIOA
#define Ain_I_LV_Pin GPIO_PIN_1
#define Ain_I_LV_GPIO_Port GPIOA
#define Aout_ATRK_Pin GPIO_PIN_4
#define Aout_ATRK_GPIO_Port GPIOA
#define Status_LED_CC_Charge_Pin GPIO_PIN_5
#define Status_LED_CC_Charge_GPIO_Port GPIOA
#define Status_LED_CV_Charge_Pin GPIO_PIN_6
#define Status_LED_CV_Charge_GPIO_Port GPIOA
#define Status_LED_CC_Discharge_Pin GPIO_PIN_7
#define Status_LED_CC_Discharge_GPIO_Port GPIOA
#define Status_LED_CV_Discharge_Pin GPIO_PIN_4
#define Status_LED_CV_Discharge_GPIO_Port GPIOC
#define Dout_Enable_Pin GPIO_PIN_5
#define Dout_Enable_GPIO_Port GPIOC

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
