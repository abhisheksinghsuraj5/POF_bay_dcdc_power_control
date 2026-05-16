// adc.c
#include "adc.h"

/* =============================================================================
 * Global state (C-only, matching declarations in adc.h)
 *
 * Notes on 'volatile':
 * - Marked volatile where values may be written/read from ISR/DMA or accessed
 *   by different execution contexts to prevent the compiler from optimizing
 *   away needed loads/stores.
 * - Keep types and names exactly as used across the project.
 * ========================================================================== */
volatile uint8_t  adc_data_ready = 0;                 /* Flag set in ADC ISR when fresh samples are ready */
volatile uint16_t ADC_VAL[NUM_CHANNELS] = {0};        /* Latest raw ADC samples (DMA/ISR updates)        */
volatile uint16_t adc_prev[NUM_CHANNELS] = {0};       /* Previous Low Pass filtered values (counts)                */
volatile uint16_t adc_avg[NUM_CHANNELS]  = {0};       /* Current Low Pass filtered values  (counts)                */

volatile float virtual_resistance = 0.0f;             /* variable virtual resistance   */
volatile float Ain_I_LV   = 0.0f;                     /* Measured output current (A) from buck boost converter          */
volatile float Ain_V_bus  = 0.0f;                     /* Measured output voltage (V)  from buck boost converter         */
volatile float Ain_V_bat  = 0.0f;                     /* Measured input  voltage (V)   for buck boost converter       */
volatile float voltage_IMONOUT = 0.0f;                /* Voltage at IMONOUT pin (V)                       */
volatile float I_set = 0.0f;                          /* Current setpoint for control loop (A)            */
float          voltage_I_LV = 0.0f;                   /* calculated output voltage for output current at corresponding uc pin     */
float          voltage_V_bus = 0.0f;                  /*  calculated output voltage at corresponding uc pin  */
float          voltage_V_bat = 0.0f;                  /* calculated input voltage at corresponding uc pin */
volatile float I_out  = 0.0f;                         /* Output current (A), same formula as Ain_I_LV     */

/* Mode selection  global variable (defined here, set from main.c before use).
 *   MODE_POTENTIOMETER or MODE_DC_SUPPLY (see adc.h)                         */
volatile uint8_t mode;

/* =============================================================================
 * Local helper
 * ========================================================================== */
/**
 * @brief Smooth a single ADC channel (in counts) with a simple EMA-like step.
 *
 * Formula (identical to original code):
 *   new_avg = prev_avg + (new_sample - prev_avg) / filter_length
 *
 * - Inputs/outputs are in raw ADC counts (uint16_t).
 * - Use a signed intermediate for (new_sample - prev_avg) to handle negatives.
 *
 * @param prev_avg       Previous filtered value (counts)
 * @param new_sample     New raw sample (counts)
 * @param filter_length  Smoothing factor (e.g., 25)
 * @return Updated filtered value (counts)
 */
static uint16_t adc_smooth_counts(uint16_t prev_avg, uint16_t new_sample, uint16_t filter_length)
{
    int32_t diff = (int32_t)new_sample - (int32_t)prev_avg;  /* signed handles x < prev */
    return (uint16_t)((int32_t)prev_avg + (diff / (int32_t)filter_length));
}

/* =============================================================================
 * Processing entry point
 *   - Clears ready flag
 *   - Filters raw ADC samples
 *   - Converts to voltages
 *   - Computes physical values (A/V)
 *   - Selects virtual_resistance based on mode
 *   - Computes I_set and applies clamp
 *
 * IMPORTANT:
 * - Assumes g_virtual_resistance_mode is set in main.c before calling.
 * - Uses the same formulas and constants as the original implementation.
 * ========================================================================== */
void Process_ADC_Data(void)
{
    adc_data_ready = 0; // Clear flag immediately (new data consumed)

    /* 1) Filter raw ADC values (counts)
     *    EMA-like update per channel:
     *      adc_avg[i] = adc_prev[i] + (ADC_VAL[i] - adc_prev[i]) / ADC_FILTER_LENGTH
     *    Then carry adc_avg forward into adc_prev for the next iteration.
     */
    for (int i = 0; i < NUM_CHANNELS; i++)
    {
        adc_avg[i]  = adc_smooth_counts(adc_prev[i], ADC_VAL[i], (uint16_t)ADC_FILTER_LENGTH);
        adc_prev[i] = adc_avg[i];
    }

    /* 2) Convert filtered ADC values to node voltages (V)
     *    voltage_X = (adc_avg[ch] / ADC_MAX_VALUE) * VREF
     *    Intermediate: voltage_IMONOUT is IMONOUT pin voltage derived from LV node.
     */

    /* 2) Convert filtered ADC values to node voltages (V) */
    voltage_I_LV    = ((float)adc_avg[ADC_CH_I_LV]  / ADC_MAX_VALUE) * VREF;  // conversion concept  described  and scaling factor is calculated in read.md file
    voltage_V_bus   = ((float)adc_avg[ADC_CH_V_BUS] / ADC_MAX_VALUE) * VREF;  // conversion concept  described  and scaling factor is calculated in read.md file
    voltage_V_bat   = ((float)adc_avg[ADC_CH_V_BAT] / ADC_MAX_VALUE) * VREF;  // conversion concept  described  and scaling factor is calculated in read.md file
    voltage_IMONOUT = ((float)voltage_I_LV / SCALING_FACTOR_V_LV);            // conversion concept  described  and scaling factor is calculated in read.md file

    /* 3) Convert node voltages to physical values
     *    - Current at IMONOUT path: Ain_I_LV and I_out (A)
     *    - Bus/Battery voltages after their respective scaling (V)
     */
    Ain_I_LV   = voltage_IMONOUT / SCALING_FACTOR_I_LV;   // conversion concept  described  and scaling factor is calculated in read.md file
    I_out      = voltage_IMONOUT / SCALING_FACTOR_I_LV;   // conversion concept  described  and scaling factor is calculated in read.md file
    Ain_V_bus  = voltage_V_bus   / SCALING_FACTOR_V_bus;  // conversion concept  described  and scaling factor is calculated in read.md file
    Ain_V_bat  = voltage_V_bat   / SCALING_FACTOR_V_bat;  // conversion concept  described  and scaling factor is calculated in read.md file

    /* 4) Select virtual_resistance based on mode
     *    MODE_POTENTIOMETER:
     *      virtual_resistance = (adc_avg[0] / ADC_MAX_VALUE) * RREF
     *
     *    MODE_DC_SUPPLY (piecewise on Ain_V_bat):
     *      Ain_V_bat <= 19.0  -> 1.0
     *      Ain_V_bat >= 25.0  -> 0.0055
     *      else               -> 1 - ((Ain_V_bat - 19) / (25 - 19))
     */
    if (mode == MODE_POTENTIOMETER)
    {


    	/*float temp_resistance = ((float)adc_avg[0] / ADC_MAX_VALUE) * RREF;

    	    if (temp_resistance > 0.0059f) {
    	        virtual_resistance = temp_resistance;
    	    } else {
    	        virtual_resistance = 0.0058f;
    	    }*/
    	virtual_resistance = 0.6f;  // test  on constant virtual resistance value




    }
    else /* MODE_DC_SUPPLY */
    {
        /* DC supply case: piecewise mapping based on battery voltage
     *     NOTE: If virtual_resistance is 0.0f (possible in DC-supply branch
     *    above when Ain_V_bat >= 25.0f), this division will be a runtime
     *    error (INF) so, minimum value is set to 0.0055 so, that it does not fixed at i_set as 10.
       */
        if (Ain_V_bat <= 19.0f) {
            virtual_resistance = 1.0f;
        } else if (Ain_V_bat >= 25.0f) {
            virtual_resistance = 0.0055f;
        } else {
            virtual_resistance = 1.0f - ((Ain_V_bat - 19.0f) / (25.0f - 19.0f));
        }
    }

    /* 5) Compute current setpoint from bus voltage and virtual_resistance
     *    I_set = (16.07 - Ain_V_bus) / virtual_resistance
     *    Clamp to I_SET_MAX_A (10 A) as per maximum rating of buck boost converter.
     */
    I_set = (16.07f - Ain_V_bus) / virtual_resistance;




    if (I_set > I_SET_MAX_A) {
        I_set = I_SET_MAX_A;
    } else if (I_set < 0.0f) {
        I_set = I_set;
    }


}
