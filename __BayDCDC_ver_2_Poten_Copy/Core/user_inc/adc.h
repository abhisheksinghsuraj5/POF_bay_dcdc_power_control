#ifndef ADC_H_
#define ADC_H_

/*
 * adc.h
 *
 * ADC data processing interface for STM32G491RE.
 * Provides filtering, scaling, and conversion of raw ADC DMA samples into
 * physical values (voltage, current) and computes the virtual resistance
 * and current setpoint for the control loop.
 *
 * C-only, no structs used — all globals and defines are explicit.
 */

#include <stdint.h>
#include <stdbool.h>

/* --------------------------------------------------------------------------
 * ADC Channel Index Definitions
 *
 * These must match the DMA rank order configured in CubeMX / HAL.
 * Used to index into ADC_VAL[], adc_prev[], adc_avg[].
 * -------------------------------------------------------------------------- */
enum {
    ADC_CH_I_COIL = 0,  /* Coil current sense channel      */
    ADC_CH_I_LV   = 1,  /* Low-voltage current sense       */
    ADC_CH_V_BUS  = 2,  /* Bus voltage sense               */
    ADC_CH_V_BAT  = 3,  /* Battery voltage sense           */
    NUM_CHANNELS  = 4   /* Total number of ADC channels    */
};

/* --------------------------------------------------------------------------
 * ADC Conversion & Scaling Constants
 * -------------------------------------------------------------------------- */
#define ADC_MAX_VALUE          4095.0f  /* 12-bit ADC full-scale value          */
#define VREF                   3.3f     /* ADC reference voltage (V)            */
#define RREF                   1.0f     /* Reference resistor value (Ohms)      */
#define SCALING_FACTOR_I_LV    0.056f   /* V → A for IMONOUT low-voltage current */
#define SCALING_FACTOR_V_bat   0.099f   /* V divider factor for battery voltage */
#define SCALING_FACTOR_V_LV    0.42f    /* V divider factor at IMONOUT pin      */
#define SCALING_FACTOR_V_bus   0.099f   /* V divider factor for bus voltage     */

/* --------------------------------------------------------------------------
 * Filtering Configuration
 * -------------------------------------------------------------------------- */
#define ADC_FILTER_LENGTH      50u      /* EMA filter divisor (higher = smoother) */

/* --------------------------------------------------------------------------
 * Limits / Safety Guards
 * -------------------------------------------------------------------------- */
#define I_SET_MAX_A            6.0f    /* Maximum allowed current setpoint (A) */

/* --------------------------------------------------------------------------
 * Virtual Resistance Modes
 *
 * MODE_POTENTIOMETER: virtual_resistance is measured from ADC channel 0.
 * MODE_DC_SUPPLY:     virtual_resistance computed from battery voltage.
 * -------------------------------------------------------------------------- */
#define MODE_POTENTIOMETER     0
#define MODE_DC_SUPPLY         1

/* --------------------------------------------------------------------------
 * Global Variables
 * These are updated in ISR and processing code.
 * Marked volatile if updated in interrupt context or by DMA.
 * -------------------------------------------------------------------------- */
extern volatile uint8_t  adc_data_ready;          /* Flag: new ADC data ready */
extern volatile uint16_t ADC_VAL[NUM_CHANNELS];   /* Latest raw ADC samples   */
extern volatile uint16_t adc_prev[NUM_CHANNELS];  /* Previous filtered values */
extern volatile uint16_t adc_avg[NUM_CHANNELS];   /* Current filtered values  */

extern volatile float    Ain_I_LV;                /* Measured LV current (A) */
extern volatile float    Ain_V_bus;               /* Measured bus voltage (V) */
extern volatile float    Ain_V_bat;               /* Measured battery voltage (V) */
extern volatile float    voltage_IMONOUT;         /* Voltage at IMONOUT pin (V) */
extern volatile float    I_set;                   /* Current control setpoint (A) */
extern volatile float    virtual_resistance;      /* Computed virtual resistance (Ohms) */
extern volatile float    I_out;                   /* Output current (A) */
extern float             voltage_I_LV;            /* Internal LV voltage (V) */
extern float             voltage_V_bus;  /* New */
extern float             voltage_V_bat;  /* New */

/* --------------------------------------------------------------------------
 * Virtual Resistance Mode Variable
 * Set from main application before processing ADC data.
 * -------------------------------------------------------------------------- */
extern volatile uint8_t  mode;

/* --------------------------------------------------------------------------
 * Function Prototypes
 * -------------------------------------------------------------------------- */
/**
 * @brief Process and filter ADC data.
 * Converts raw samples into scaled voltages and currents,
 * updates virtual resistance and current setpoint.
 */
void Process_ADC_Data(void);

#endif /* ADC_H_ */
