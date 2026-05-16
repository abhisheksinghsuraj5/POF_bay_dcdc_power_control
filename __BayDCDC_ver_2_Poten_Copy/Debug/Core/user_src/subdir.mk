################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Core/user_src/adc.c \
../Core/user_src/coverter_enable.c \
../Core/user_src/dac.c \
../Core/user_src/pid.c \
../Core/user_src/test_dac.c \
../Core/user_src/test_gpio.c 

OBJS += \
./Core/user_src/adc.o \
./Core/user_src/coverter_enable.o \
./Core/user_src/dac.o \
./Core/user_src/pid.o \
./Core/user_src/test_dac.o \
./Core/user_src/test_gpio.o 

C_DEPS += \
./Core/user_src/adc.d \
./Core/user_src/coverter_enable.d \
./Core/user_src/dac.d \
./Core/user_src/pid.d \
./Core/user_src/test_dac.d \
./Core/user_src/test_gpio.d 


# Each subdirectory must supply rules for building sources it contributes
Core/user_src/%.o Core/user_src/%.su Core/user_src/%.cyclo: ../Core/user_src/%.c Core/user_src/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32G491xx -c -I../Core/Inc -I../Drivers/STM32G4xx_HAL_Driver/Inc -I../Drivers/STM32G4xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32G4xx/Include -I../Drivers/CMSIS/Include -I"C:/Users/suraabh/Desktop/mobile charger/bay_dcdc/__BayDCDC_ver_2_Poten_Copy/Core/user_inc" -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Core-2f-user_src

clean-Core-2f-user_src:
	-$(RM) ./Core/user_src/adc.cyclo ./Core/user_src/adc.d ./Core/user_src/adc.o ./Core/user_src/adc.su ./Core/user_src/coverter_enable.cyclo ./Core/user_src/coverter_enable.d ./Core/user_src/coverter_enable.o ./Core/user_src/coverter_enable.su ./Core/user_src/dac.cyclo ./Core/user_src/dac.d ./Core/user_src/dac.o ./Core/user_src/dac.su ./Core/user_src/pid.cyclo ./Core/user_src/pid.d ./Core/user_src/pid.o ./Core/user_src/pid.su ./Core/user_src/test_dac.cyclo ./Core/user_src/test_dac.d ./Core/user_src/test_dac.o ./Core/user_src/test_dac.su ./Core/user_src/test_gpio.cyclo ./Core/user_src/test_gpio.d ./Core/user_src/test_gpio.o ./Core/user_src/test_gpio.su

.PHONY: clean-Core-2f-user_src

