#ifndef __DAC_H__
#define __DAC_H__

#include "main.h"

/*==============================================================
 * @file    dac.h
 * @brief   Header file for DAC control functions.
 *          Provides the prototype for setting DAC output voltage.
 *==============================================================*/

/**
 * @brief  Set the output voltage for DAC channel 1.
 *
 * @param  voltage  Desired output voltage in volts (float).
 *                  Will be clamped to the maximum safe value defined in dac.c.
 *
 * @note   The actual output range depends on the DAC reference voltage
 *         and any external circuitry (buffers, dividers, etc.).
 */
void Set_DAC_Output(float voltage);

#endif /* __DAC_H__ */
