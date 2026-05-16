// adc.h
#ifndef ADC_H
#define ADC_H


#include <stdint.h>

#define NUM_CHANNELS 4

extern volatile uint8_t adc_data_ready;
extern volatile uint16_t ADC_VAL[NUM_CHANNELS];
extern volatile uint16_t adc_prev[NUM_CHANNELS];
extern volatile uint16_t adc_avg[NUM_CHANNELS];

void Process_ADC_Data(void);

#endif

