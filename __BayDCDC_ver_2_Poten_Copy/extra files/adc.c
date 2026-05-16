// adc.c
#include <adc.h> // Include the header file for declarations


volatile uint8_t adc_data_ready = 0;
volatile uint16_t ADC_VAL[NUM_CHANNELS] = {0};
volatile uint16_t adc_prev[NUM_CHANNELS] = {0};
volatile uint16_t adc_avg[NUM_CHANNELS] = {0};


void Process_ADC_Data(void)
{
    adc_data_ready = 0; // Clear flag

    for (int i = 0; i < NUM_CHANNELS; i++)
    {
        adc_avg[i] = adc_prev[i] + (ADC_VAL[i] - adc_prev[i]) / 25;
        adc_prev[i] = adc_avg[i];
    }

    // Optional: Do something with adc_avg[]
}
