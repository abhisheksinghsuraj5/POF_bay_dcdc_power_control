/**
 * @file    converter_enable.c
 * @brief   Enable/disable the converter based on Din_enable and request a reset when pressed.
 *
 * Behavior (unchanged):
 * - If Din_enable equals BUTTON_PRESSED:
 *     -> Drive Dout_Enable LOW and also trigger a software reset.
 * - Otherwise:
 *     -> Drive Dout_Enable HIGH (converter enabled).
 *
 * Assumptions:
 * - BUTTON_PRESSED is defined in converter_enable.h and matches the electrical level
 *   of a "pressed" input (e.g., 1 for active-high, 0 for active-low).
 * - Din_enable_GPIO_Port / Din_enable_Pin and Dout_Enable_GPIO_Port / Dout_Enable_Pin
 *   are generated/declared by CubeMX (in main.h).
 */

#include "converter_enable.h"

void enable_converter(void)
{
    /* Read current state of the enable/button input */
    if (HAL_GPIO_ReadPin(Din_enable_GPIO_Port, Din_enable_Pin) == BUTTON_PRESSED)
    {
        /* Input indicates "pressed/active": disable converter and reset MCU */
        HAL_GPIO_WritePin(Dout_Enable_GPIO_Port, Dout_Enable_Pin, GPIO_PIN_RESET);
        HAL_NVIC_SystemReset();  // Triggers a software reset

    }
    else
    {
        /* Input indicates "not pressed/inactive": keep converter enabled */
        HAL_GPIO_WritePin(Dout_Enable_GPIO_Port, Dout_Enable_Pin, GPIO_PIN_SET);

    }
}

