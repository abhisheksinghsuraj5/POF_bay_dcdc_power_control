

/* to test gpio digital input and output pin need to call below functions in while (1) in main function in main.c file, also make sure that inside  void SysTick_Handler(void)
 * in stm32g4xx_it.c file timer_flag variable should be disable, otherwise it keep interrupting at 1ms which will be difficult to to analyze signal from microcontroller  */


/*  */





// verify_config.c
#include <test_gpio.h>
#include "main.h" // Include this if GPIO definitions are in main.h

#define PRESSED       0



void Dout_Enable_verify(void)
{
    // Toggle PA3
    HAL_GPIO_TogglePin(GPIOC, Dout_Enable_Pin);

    // Read the new state of PA3
    GPIO_PinState pin_state = HAL_GPIO_ReadPin(GPIOC, Dout_Enable_Pin);

    // Control status_led_2_out_Pin based on PA3 state
    if (pin_state == GPIO_PIN_SET)
    {
        HAL_GPIO_WritePin(GPIOA, Status_LED_CC_Charge_Pin, GPIO_PIN_SET);
    }
    else
    {
        HAL_GPIO_WritePin(GPIOA, Status_LED_CC_Charge_Pin, GPIO_PIN_RESET);
    }

    HAL_Delay(3000); // Maintain 500 ms cycle
}



void status_LED_CV_Charge_verify(void)
{
    // Toggle PA3
    HAL_GPIO_TogglePin(GPIOA, Status_LED_CV_Charge_Pin);

    // Read the new state of PA3
    GPIO_PinState pin_state = HAL_GPIO_ReadPin(GPIOA, Status_LED_CV_Charge_Pin);

    // Control status_led_2_out_Pin based on PA3 state
    if (pin_state == GPIO_PIN_SET)
    {
        HAL_GPIO_WritePin(GPIOA, Status_LED_CC_Charge_Pin, GPIO_PIN_SET);
    }
    else
    {
        HAL_GPIO_WritePin(GPIOA, Status_LED_CC_Charge_Pin, GPIO_PIN_RESET);
    }

    HAL_Delay(2000); // Maintain 2000 ms cycle
}


void status_LED_CC_Charge_verify(void)
{
HAL_GPIO_WritePin(GPIOA, Status_LED_CC_Charge_Pin, GPIO_PIN_SET);
HAL_Delay(200);
HAL_GPIO_WritePin(GPIOA, Status_LED_CC_Charge_Pin, GPIO_PIN_RESET);
HAL_Delay(200);
}



void status_LED_CC_Discharge_verify(void)
{
    // Toggle PA3
    HAL_GPIO_TogglePin(GPIOA, Status_LED_CC_Discharge_Pin);

    // Read the new state of PA3
    GPIO_PinState pin_state = HAL_GPIO_ReadPin(GPIOA, Status_LED_CC_Discharge_Pin);

    // Control status_led_2_out_Pin based on PA3 state
    if (pin_state == GPIO_PIN_SET)
    {
        HAL_GPIO_WritePin(GPIOA, Status_LED_CC_Charge_Pin, GPIO_PIN_SET);
    }
    else
    {
        HAL_GPIO_WritePin(GPIOA, Status_LED_CC_Charge_Pin, GPIO_PIN_RESET);
    }

    HAL_Delay(2000); // Maintain 500 ms cycle
}


void status_LED_CV_Discharge_verify(void)
{
    // Toggle PA3
    HAL_GPIO_TogglePin(GPIOC, Status_LED_CV_Discharge_Pin);

    // Read the new state of PA3
    GPIO_PinState pin_state = HAL_GPIO_ReadPin(GPIOC, Status_LED_CV_Discharge_Pin);

    // Control status_led_2_out_Pin based on PA3 state
    if (pin_state == GPIO_PIN_SET)
    {
        HAL_GPIO_WritePin(GPIOA, Status_LED_CC_Charge_Pin, GPIO_PIN_SET);
    }
    else
    {
        HAL_GPIO_WritePin(GPIOA, Status_LED_CC_Charge_Pin, GPIO_PIN_RESET);
    }

    HAL_Delay(2000); // Maintain 500 ms cycle
}



void Din_charge_discharge_verify(void)
{
	if (HAL_GPIO_ReadPin(GPIOC, Din_enable_Pin) == PRESSED)
		{
			HAL_GPIO_WritePin(GPIOA, Status_LED_CC_Charge_Pin, GPIO_PIN_SET);  // If input is LOW (pressed or active low), turn LED on
		}
	else
		{
			HAL_GPIO_WritePin(GPIOA, Status_LED_CC_Charge_Pin, GPIO_PIN_RESET);  // If input is HIGH (not pressed), turn LED of
		}
}


void Din_enable_verify(void)
{
	if (HAL_GPIO_ReadPin(GPIOC, Din_charge_discharge_Pin) == 1)
		{
			HAL_GPIO_WritePin(GPIOA, Status_LED_CC_Charge_Pin, GPIO_PIN_SET);
			HAL_Delay(2000);
			HAL_GPIO_WritePin(GPIOA, Status_LED_CC_Charge_Pin, GPIO_PIN_RESET);
			HAL_Delay(2000);
		}
	else
		{
			HAL_GPIO_WritePin(GPIOA, Status_LED_CC_Charge_Pin, GPIO_PIN_RESET);  // If input is HIGH (not pressed), turn LED of
		}
}









