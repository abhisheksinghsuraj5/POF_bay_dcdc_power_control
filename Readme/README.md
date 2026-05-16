
# Design and Implementation of power Control System  Using TI LM5177 and STM32G491RE


This project presents the design and implementation of a low-level discharge control system for a multi-bay battery setup using TI's LM5177 buck-boost DC-DC converter and STM32G491RE microcontroller. The system aims to manage dynamic current sharing across multiple battery bays connected to a common low-voltage bus (LV-Bus), ensuring safe and efficient discharge based on battery state-of-charge (SOC) and internal resistance modeling.

Each BayDCDC converter operates in constant current (CC) mode with voltage limitations, and the STM32G491RE is programmed to monitor voltage and current parameters in real-time. The control algorithm dynamically distributes current among the bays using an Ri-based approach, optimizing load sharing and preventing over-discharge. The project includes hardware integration, software development using STM32 HAL libraries, and validation through experimental testing.

##  Scope of the project

This project focuses on implementing a bidirectional DC-DC converter power control system for battery management with three operational modes: Constant Current (CC) Charging, Constant Voltage (CV) Charging, and CC/Unlimited Discharge. 
During charging, and if the system is in CC mode, where the current is regulated to a predefined setpoint (I_set) to ensure safe and efficient energy transfer. 
As the load decreases, its voltage gradually increases. When the voltage reaches the defined upper limit (U_Limit), the system transitions to CV mode. 
In CV mode, the voltage is held constant at this limit, and the charging current naturally decreases as the load decreases. 
For discharging, the system operates in CC or unlimited discharge mode, allowing controlled or unrestricted current flow depending on application requirements. 
In this work, the main focus is to implement discharge mode.

![charging_discharging_mode](charging_discharging_mode.png)

# Documentation

## 1.  Microcontroller

  ![Image of Micro controller used](img_uc.png)

Summary of the key features of the STM32G491RE microcontroller:

---

### 1.1 Core & Performance
- **Arm Cortex-M4** 32-bit CPU with **FPU** (Floating Point Unit)
- Runs at **up to 170 MHz**, delivering **213 DMIPS**
- Includes **DSP instructions** and **MPU** (Memory Protection Unit)
- **ART Accelerator** for zero-wait-state flash execution

---


### 1.1.1 Memory
- **Up to 512 KB Flash** with ECC and protection features (PCROP, OTP)
- **112 KB SRAM** with parity check
- **Quad-SPI** and **external memory interface** (supports SDRAM, PSRAM)

---

### 1.1.2 Power & Reset
- Operates from **1.71 V to 3.6 V**
- Supports **BOR**, **POR**, **PDR**, and **PVD**
- Multiple **low-power modes**: Sleep, Stop, Standby, Shutdown
- **VBAT** for RTC and backup registers

---

### 1.1.3 Timers
- **15 timers** including:
  - General-purpose timers with PWM, capture/compare
  - Advanced control timers with dead-time insertion

---

### 1.1.4 Communication Interfaces
- Multiple **USART/UARTs** (ISO7816 smartcard support)
- **I2C**, **SPI**, **CAN**, **USB Type-C™/USB PD (UCPD)**

---

### 1.1.5 Analog Features
- **3 ADCs** with up to **16-bit resolution**
- Sampling rate up to **5 MSPS**

---
##  1.2 Microcontroller Configured Pins


![configured pins in microcontroller](img_pin_uc.png)

In the current configuration of the STM32G491RE, the following pins are assigned specific roles for controlling and monitoring the Bay DCDC system:

PC13 is configured as a digital input for controlling charge/discharge operations (Din_charge_discharge)  **Not used** .

PC14 is used as a digital input to enable the converter (Din_enable)  **Not used**.

PC2 is used as an analog input to measure the bus voltage (output voltage of convereter) (Ain_V_bus).

PC3 is used as an analog input to measure the battery voltage (input volatge) (Ain_V_bat).

PA0 is configured as an analog input to monitor the coil current but used for change the virtual resistance using potentiometer (Ain_I_coil).     

PA1 is configured as an analog input to monitor the low-voltage current (output current) (Ain_I_LV).

PA4 is used as an analog output for controlling the output volatge of convereter(Aout_A_TRK).

PA5 drives an LED indicating constant current charging status  (Status_LED_CC_Charge)  **Not used** .

PA6 drives an LED indicating constant voltage charging status (Status_LED_CV_Charge) **Not used** .

PA7 drives an LED indicating constant voltage discharge status (Status_LED_CC_Discharge) **Not used** .

PC4 drives an LED indicating constant current discharge status (Status_LED_CV_Discharge) **Not used** .

PC5 is configured as a digital output to enable convereter (Dout_Enable) .

---

## 1.3 Testing of each configured pins on Microcontroller

**PA4 --> DAC**  (files test_dac.c and test_dac.h)

To test this DAC pin, It needs to call CheckDACOutput() function inside  while (1) loop in main function in main.c file. also make sure that inside void Systick_Handler(void) in stm32g4xx_it.c file , timer_flag variable should be disable otherwise it will keep interrupting at 1 ms which will make difficult to analyze dac signals. Check in saelae logic analyzer PA4 pin to get analog signal.

**PC5 --> digital output pin**  (files test_gpio.c and test_gpio.h)

To test gpio digital output pin, Dout_Enable_verify(void)   function   needs to be called in while (1) in main function in main.c file, also make sure that inside  void SysTick_Handler(void)
 in stm32g4xx_it.c file timer_flag variable should be disable, otherwise it keep interrupting at 1ms which will be difficult to to analyze signal from microcontroller. Check in saelae logic analyzer PA4 pin to get analog signal . Notes: For every 3 seconds, signal will keep toggling.


**PA6 --> digital output pin**  (files test_gpio.c and test_gpio.h)

To test gpio digital output pin, status_LED_CV_Charge_verify(void)   function   needs to be called in while (1) in main function in main.c file, also make sure that inside  void SysTick_Handler(void) in stm32g4xx_it.c file timer_flag variable should be disable, otherwise it keep interrupting at 1ms which will be difficult to to analyze signal from microcontroller. Check in saelae logic analyzer PA6 pin to get analog signal . Notes: For every 2 seconds, signal will keep toggling.

**PA5 --> digital output pin**  (files test_gpio.c and test_gpio.h)

To test gpio digital output pin, status_LED_CC_Charge_verify(void)   function   needs to be called in while (1) in main function in main.c file, also make sure that inside  void SysTick_Handler(void) in stm32g4xx_it.c file timer_flag variable should be disable, otherwise it keep interrupting at 1ms which will be difficult to to analyze signal from microcontroller. Check in saelae logic analyzer PA6 pin to get analog signal . Notes: For every 0.2 seconds, signal will keep toggling.


**PA7 --> digital output pin**  (files test_gpio.c and test_gpio.h)

To test gpio digital output pin, status_LED_CC_Discharge_verify(void)   function   needs to be called in while (1) in main function in main.c file, also make sure that inside  void SysTick_Handler(void) in stm32g4xx_it.c file timer_flag variable should be disable, otherwise it keep interrupting at 1ms which will be difficult to to analyze signal from microcontroller. Check in saelae logic analyzer PA6 pin to get analog signal . Notes: For every 2 seconds, signal will keep toggling.


**PC4 --> digital output pin**  (files test_gpio.c and test_gpio.h)

To test gpio digital output pin, Din_charge_discharge_verify(void)   function   needs to be called in while (1) in main function in main.c file, also make sure that inside  void SysTick_Handler(void) in stm32g4xx_it.c file timer_flag variable should be disable, otherwise it keep interrupting at 1ms which will be difficult to to analyze signal from microcontroller. Check in saelae logic analyzer PA6 pin to get analog signal . Notes: if blue onboard button is pressed , on board led will be on otherwise off.


**PC5 --> digital output pin**  (files test_gpio.c and test_gpio.h)

To test gpio digital output pin, Din_enable_verify(void)   function   needs to be called in while (1) in main function in main.c file, also make sure that inside  void SysTick_Handler(void) in stm32g4xx_it.c file timer_flag variable should be disable, otherwise it keep interrupting at 1ms which will be difficult to to analyze signal from microcontroller. Check in saelae logic analyzer PA6 pin to get analog signal . Notes:  For every 2 seconds LED will keep toggling.


## 1.4 Testing of configured ADC on Microcontroller

 In debug session, check in live expressions these variables ( ADC_VAL[NUM_CHANNELS],  adc_prev[NUM_CHANNELS], adc_prev[NUM_CHANNELS], adc_avg[NUM_CHANNELS] = {0}) should give some value when potentionmeter is connected to pins PA0, PA1, PC2, PC3) 
which verify that these pins are configured as analog input pins.

/*  function  void HAL_ADC_ConvCpltCallback(ADC_HandleTypeDef *hadc)  in main.c file   enable line HAL_GPIO_TogglePin(GPIOA, GPIO_PIN_5);  check in salae logic analyzer it should toggle at 100 us  which verify that sampling is happening at 10khz.


## 1.5 Testing of configuration of Systick_1 ms on Microcontroller

write below code   in while(1) in main loop in main.c file  and check and  test pin A5 in saelae logic analyzer the digital output should give  1 ms toggling graph.
 
 
 	  if (timer_flag)
	  {

		  HAL_GPIO_TogglePin(GPIOA, GPIO_PIN_5);

	  	  timer_flag = false;
	  }
 



  In stm32g4xx_it.c  the  void SysTick_Handler(void) has handled to make 1 ms loop.  if loop crossess 1 ms, the function void SysTick_Handler(void)  can be used to handle the issue of loop more than 1 ms.


---

#  2. DCDC converter TI LM5177
---

![TI LM5177](img_TI_LM5177.png)

 ## 2.1 Summary of the key features of the TI LM5177 Converter: 
---


Wide Input Voltage Range: 3.5V to 60V (up to 85V absolute max)

Output Voltage Range: 3.3V to 60V

Low Quiescent Current:

Shutdown: 3 µA

Operating: 60 µA

Bidirectional Control: ±3% reverse current limit accuracy for precise charging

Current Monitoring: Average input/output current monitor or limiter

Dynamic Output Tracking: Supports PWM or analog input signals

Power Save Mode (PSM): High efficiency at light loads

Integrated Gate Drivers:

2A peak current

Bootstrap diode with over/undervoltage protection

Fixed Frequency Operation: Up to 600 kHz

Synchronization & Spread Spectrum: External clock sync and EMI reduction

Protection Features:

Adjustable undervoltage protection

Hiccup mode for overcurrent/short protection

---

 ## 2.2 Pins Used in converter
Pin 3 – Vin
 
Function: Input voltage supply to the controller.

Details: This is where the external power source is connected. The LM5177 operates over a wide input voltage range (typically 4V to 55V), and this pin powers the internal circuitry.


Pin 4 – EN/UVLO (Enable / Under-Voltage Lockout)

Function: Enables the controller and sets the UVLO threshold.

Details:
A voltage divider connected to this pin can set the minimum input voltage required to enable the device.
Pulling this pin high enables the controller; pulling it low disables it.


Pin 6 – IMONOUT (Current Monitor Output)

Function: Provides a voltage proportional to the output current.

Details:
Useful for monitoring load current.
Can be used for system diagnostics or current sharing in multi-phase systems.

Pin 16 – SS/ATRK (Soft Start / Analog Tracking)

Function: Controls soft-start and output voltage tracking.

Details:
A capacitor connected here sets the soft-start time.
Can also be used to track another voltage during startup, useful in sequencing applications.


Pin 20 – Vout

Function: Output voltage of the converter.

Details:
This is the regulated output voltage delivered to the load.
The LM5177 can regulate this voltage in buck, boost, or buck-boost mode depending on input conditions.

---


# 3. Integration of Microcontroller and converter

![connections between Microcontroller and convereter](img_int_uc_conv.png)

### Pin 20  Vout (conv)  ---->   PC 2  Ain_V_bus   (UC)

In the file adc.c, SCALING_FACTOR_V_bus =  3.3/(30 + 3.3)  = 0.099 . From the image It can be calculated using voltage divider rule.


### Pin 3  Vin (conv)    ---->   PC 3  A_in_V_bat   (UC)

In the file adc.c, SCALING_FACTOR_V_bat =  3.3/(30 + 3.3)  = 0.099 . From the image It can be calculated using voltage divider rule.


### Pin 6 IMONOUT (conv)  ---->  PA 1  Ain_I_LV   (UC)

voltage at IMONOUT pin to Ain_I_LV  (UC)

In the file adc.c, SCALING_FACTOR_V_LV =  6.8/(6.8 + 9.1)  = 0.42 . From the image It can be calculated using voltage divider rule.

Once volatge is calculated at microcontroller pin (PA1) i.e V_imonout, then need to calculate the current.

V_imonout =     d ( Visns ) * gm  *  R_imon      (R_imon = R17 = 82 k ohm)  given in datasheet pg 28 formula no.  16.

d(Visns)  =  I_out * R sense      ( R sense =  R6 = 4 m Ohm) in schematic diagram

I_out =   V_imonout  / (gm  *  R_imon  * R sense)   

(calculated using experiment gm = 0.17 mS)

I_out =  V_imonout  / 0.056.

so , SCALING_FACTOR_I_LV   =  0.056  .


### PC5 (Dout_Enable) uc   to   4 ( EN/ UVLO)   conv.

The Enable (EN) pin controls the activation of the converter. When the pin voltage is below 0.6 V, the device enters a shutdown state. To enable the device, the pin voltage must be increased above 0.65 V.

To control the buck-boost converter, the Dout_Enable pin provides logic signals of 0 V (reset state) and 3.3 V (set state) to the EN/UVLO input.

An onboard push button connected to PC13 is used to generate these signals. When the button is pressed (logic 0), the buck-boost converter is turned off. When the button is released (logic 1), the buck-boost converter is turned on.

| Button State | Dout_Enable Pin | Converter State |
| ------------ | --------------- | --------------- |
| Pressed (0)  | Reset (0 V)     | Off             |
| Released (1) | Set (3.3 V)     | On              |



### PA4 (Aout_ATRK) uc   to   16 ( SS/ATRK)   conv.

The output voltage of the LM5177 buck-boost converter can be controlled using the DAC output of the microcontroller (PA4, labeled Aout_ATRK). A resistor divider network is used to scale the DAC output voltage before it reaches the SS/ATRK pin of the LM5177.

Resistor Divider Scaling

The resistor divider provides a scaling factor defined as:

Scaling Factor = 4.7 / 13.8 = 0.34

Therefore, the voltage at the SS/ATRK pin is calculated as:

V_SS/ATRK = V_PA4 × 0.34

LM5177 Behavior Based on SS/ATRK Voltage

When SS/ATRK is between 0 V and 1.0 V:
The LM5177 uses this voltage as its reference.
The output voltage is determined by:

V_OUT = V_SS/ATRK × 16

When SS/ATRK exceeds 1.0 V:

The internal reference is used instead, and the output voltage is fixed at 16 V.

| PA4 Voltage (V) | SS/ATRK Voltage (V) | Output Voltage (V) |
| --------------- | ------------------- | ------------------ |
| 0.75            | 0.255               | ≈ 4.08             |
| 1.21            | 0.411               | ≈ 6.58             |
| 1.51            | 0.513               | ≈ 8.21             |
| 2.27            | 0.772               | ≈ 12.35            |
| 3.20            | 1.088               | 16.00 (max)        |




#  4.  Function Block Diagram for different logic Implemented.

## 4.1 converter_enable.c 

![FBD Convereter_enable.c](img_converter_enable.png)

### 4.2 adc.c 

![FBD adc.c](img_adc.c.png)

### 4.3 pid.c

![FBD pid.c](img_pid.c.png)

### 4.4 dac.c

![FBD dac.c](img_dac.c.png)



###  5.  PID Control Loop

The diagram (PID_control_loop.png) represents a closed-loop current control architecture for a DC/DC converter based on the LM5177 controller. The system begins with the generation of a reference current Iset, which is calculated using the equation { Ilv1 = (Ulv0 − Ulv1) / Rid } Here, Ulv0 is a fixed reference voltage (15 V or 16 V), and Ulv1 is the feedback voltage from the low-voltage (LV) bus. The potentiometer Rid, adjustable between 0.1 Ω and 1 Ω, allows fine-tuning of the desired current setpoint. This approach ensures flexibility in defining the operating point for different load conditions. The calculated Iset is then compared with the actual load current Ilv1, measured at the LV bus, to generate an error signal. This error represents the deviation between the desired and actual current, forming the basis for closed-loop control.


The error signal is processed by a PID controller, which dynamically adjusts the duty cycle of the LM5177 DC/DC converter to minimize the error and maintain the target current. The PID algorithm combines proportional, integral, actions to achieve fast response, eliminate steady-state error, under transient conditions. The LM5177 operates as a synchronous buck-boost converter, enabling bidirectional power flow and wide input voltage range, which is critical for applications such as charging systems 48 V to 12 V conversion or energy storage systems. Continuous feedback of both voltage (Ulv1) and current (Ilv1) ensures accurate regulation and robustness against load variations. 

![PID_control_loop](PID_control_loop.png)



###  6.  Current Project Status and Observations

The DC/DC converter system is controlled by the STM32G491RE microcontroller through the ATRK output pin. During operation with a single converter pair, the system achieved the expected performance. However, a significant fluctuation in the output current (I_out) was observed. This behavior is shown in img_pid_filter_25.jpeg, obtained using a low-pass averaging filter with a length of 25.

![img_pid_filter_25.jpeg](img_pid_filter_25.jpeg)

The fluctuation was reduced by increasing the filter length to 50, resulting in improved current stability. The corresponding results are shown in img_pid_filter_50.jpeg.

![img_pid_filter_50.jpeg](img_pid_filter_50.jpeg)


When two DC/DC converters were connected in parallel and controlled by the same microcontroller while sharing a resistive load of approximately 5.5 Ω, current hogging was observed. This effect is evident in img_two_conv_iout_r_0.1.jpeg and img_two_conv_iout_r_1.0.jpeg, where the output current exhibits noticeable fluctuations.

![img_two_conv_iout_r_0.1.jpeg](img_two_conv_iout_r_0.1.jpeg)
![img_two_conv_iout_r_1.0.jpeg](img_two_conv_iout_r_1.0.jpeg)


Adding a 1 Ω series resistor to each converter output enabled proper load sharing and produced a stable DC output current. However, this approach introduced additional power loss due to the resistors.

The root cause of the load-sharing issue lies in the control structure. Each converter uses its ATRK output pin to regulate its output voltage via a PID feedback loop. When connected in parallel, both converters behave as voltage-controlled sources that independently attempt to maintain the same output voltage. This results in interaction between the control loops, causing instability, poor load sharing, and current hogging.

This behavior is further illustrated in the following images, which show the ATRK pin voltage and corresponding output voltage under different load conditions:
img_two_conv_r0.6_vout.jpeg, img_two_conv_r2.0_vout.jpeg, img_two_conv_r1.0_vout.jpeg, and img_two_conv_r0.1_vout.jpeg.


![img_two_conv_r0.6_vout.jpeg](img_two_conv_r0.6_vout.jpeg)
![img_two_conv_r2.0_vout.jpeg](img_two_conv_r2.0_vout.jpeg)
![img_two_conv_r1.0_vout.jpeg](img_two_conv_r1.0_vout.jpeg)
![img_two_conv_r0.1_vout.jpeg](img_two_conv_r0.1_vout.jpeg)


###  7. Outlook and Future Work


To improve system performance and enable reliable parallel operation, further development of the hardware and control strategy is required.

The current configuration allows voltage control through the ATRK pin but lacks dedicated current regulation. As a result, stable load sharing between multiple converters cannot be ensured. To address this limitation, a new power converter design is required—one that integrates both voltage and current control functions. This enhancement would allow coordinated operation of multiple converters without the need for external balancing resistors, minimizing power losses and improving efficiency.































  






