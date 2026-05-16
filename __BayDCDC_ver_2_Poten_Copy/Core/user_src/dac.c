#include "dac.h"
#include <math.h>  // For roundf()

/*==============================
 * DAC Configuration Constants
 *==============================*/
#define DAC_MAX_VOLTAGE    3.3f     // Maximum allowable output voltage (due to hardware limits, e.g., external buffer or divider)
#define DAC_REF_VOLTAGE    3.3f     // DAC reference voltage (Vref) provided to the DAC
#define DAC_RESOLUTION     4095.0f  // DAC resolution for 12-bit mode (0–4095)

extern DAC_HandleTypeDef hdac1;     // DAC handle (configured in CubeMX)

/**
 * @brief  Sets the DAC output voltage on DAC channel 1.
 *         This function ensures the voltage is within the allowable range,
 *         converts it to a corresponding 12-bit DAC code, and writes it to the DAC.
 *
 * @param  voltage  Desired output voltage in volts (float).
 *                  Values above DAC_MAX_VOLTAGE are clamped to the maximum allowed.
 *
 * @note   The actual DAC output range is determined by DAC_REF_VOLTAGE and any
 *         external circuitry (e.g., voltage dividers, op-amps).
 */

/* this function helps in convertering dac value given to this function same analog value will come out from the corresponding pin,
 *  and then further scaled value goes to atrk pin of buck boost converter */
void Set_DAC_Output(float voltage)
{
    /* Clamp the requested voltage to the valid range (0 V to DAC_MAX_VOLTAGE) */
    if (voltage < 0.0f)
    {
        voltage = 0.0f;
    }
    else if (voltage > DAC_MAX_VOLTAGE)
    {
        voltage = DAC_MAX_VOLTAGE;
    }

    /* Convert the voltage to a DAC digital value (12-bit resolution) */
    uint32_t dac_value = (uint32_t)((voltage / DAC_REF_VOLTAGE) * DAC_RESOLUTION);

    /* Write the computed value to DAC channel 1 */
    HAL_DAC_SetValue(&hdac1, DAC_CHANNEL_1, DAC_ALIGN_12B_R, dac_value);

    /* Start DAC channel 1 (safe to call multiple times) */
    HAL_DAC_Start(&hdac1, DAC_CHANNEL_1);


}
