#ifndef PID_H
#define PID_H

#include "main.h"

// Global setpoint variable
extern float setpoint;

// PID controller function
float PID_Compute(float sp, float actual);

#endif // PID_H

