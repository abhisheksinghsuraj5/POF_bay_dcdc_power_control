/**
 * @file    converter_enable.h
 * @brief   Interface for converter enable control functions.
 *
 * Defines constants and function prototypes for enabling or disabling
 * the buck boost converter based on an  digital input signal from board.
 */

#ifndef CONVERTER_ENABLE_H
#define CONVERTER_ENABLE_H

#include "stm32g4xx_hal.h"
#include "main.h"

/**
 * @brief Logical value representing a pressed/active button or enable signal.
 *
 * Set to 1 for active-high inputs, or 0 for active-low inputs,
 * depending on your hardware configuration.
 */
#define BUTTON_PRESSED 1

/**
 * @brief Controls the converter enable output based on Din_enable state.
 *
 * - If Din_enable == BUTTON_PRESSED:
 *     -> Drives Dout_Enable LOW and triggers a software reset.
 * - Otherwise:
 *     -> Drives Dout_Enable HIGH (converter remains enabled).
 */
void enable_converter(void);

#endif /* CONVERTER_ENABLE_H */
