
/* to test dac pin  need to call CheckDACOutput() function in while (1) in main function in main.c file. Check in saelae logic analyzer pa4 pin you will get analog signal and
 *  also make sure that inside  void SysTick_Handler(void) in stm32g4xx_it.c file ,   timer_flag variable should be disable, otherwise it keep interrupting at 1ms which will be difficult to to analyze dac signals */




#include <test_dac.h>
#include "stm32g4xx_hal.h"

extern DAC_HandleTypeDef hdac1;  // Declare the DAC handle from main.c or wherever it's defined

static float value = 0.2f;

void CheckDACOutput(void)
{
    uint32_t var;

    var = (uint32_t)(value * ((float)(0xFFF + 1)) / 3.3f);  // Convert voltage to DAC value
    HAL_DAC_SetValue(&hdac1, DAC_CHANNEL_1, DAC_ALIGN_12B_R, var);

    value += 0.5f;
    HAL_Delay(5);

    if (value > 3.3f)
        value = 0.2f;
}
