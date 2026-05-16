#include "pid.h"
#include "adc.h"


/* -------- Tunables / constants  -------- */
#define INTEGRAL_MIN            (-200.0)
#define INTEGRAL_MAX            ( 200.0)
#define OUTPUT_CLAMP_THRESHOLD  (102.0)
#define VBAT_MIN                (  5.0f)
#define VREF_PID                (  3.3f)

/* -------- PID  Tunables constants  -------- */
static double kp = 0.8;
static double ki = 0.5;
static double kd = 0.0;

/* -------- Internal state  -------- */
static uint32_t last_time = 0;
static uint32_t now = 0;
static double integral = 0.0;
static double previous = 0.0;
static float error = 0.0;
static double derivative = 0.0;
static float output = 0.0;
static double dt = 0.0;
static double output_atrk = 0.0;

/* this function help to calculate the value of dt */
static double calc_dt(uint32_t t_now, uint32_t t_last) {
    /* Keeps original scaling: (now - last_time) / 100.0 => ~0.01 s steps */
    return (double)(t_now - t_last) / 100.0;
}


/* this function help to clamp the values */
static double clampd(double v, double vmin, double vmax) {
    if (v > vmax) return vmax;
    if (v < vmin) return vmin;
    return v;
}

static double pid_sum(double p, double i, double d,
                      double e, double integ, double deriv) {
    /* (kp*error) + (ki*integral) + (kd*derivative) */
    return (p * e) + (i * integ) + (d * deriv);
}

static float map_output_to_atrk(double out, float vbat) {
    /* Original gating: only produce output when battery > 5.0 V  then output of this function will be range from 0 to 3.3
      when battery < 5.0 V  then output of this function will be range from 0  *  */

    if (vbat > VBAT_MIN) {
        return (float)((out / 100.0) * VREF_PID);
    }
    return 0.0f;
}

/* -------- PID -------- */
float PID_Compute(float setpoint, float actual) {

    now = HAL_GetTick();                 /* get current tick */
    dt = calc_dt(now, last_time);        /* becomes ~0.01 with your scaling */
    last_time = now;

    /* Guard against divide-by-zero on the very first call */
    if (dt == 0.0) {
        return (float)output_atrk;
    }

    error = (double)setpoint - (double)actual;   /* error */
    integral += error * dt;                      /* integral */
    derivative = 0.0;        /* derivative */
    previous = error;

    /* Clamp integral  */
    integral = clampd(integral, INTEGRAL_MIN, INTEGRAL_MAX);

    /* PID sum (unchanged math) */
    output = pid_sum(kp, ki, kd, error, integral, derivative);

    /* Keep your side-effect on integral when output exceeds threshold */
    if (output > OUTPUT_CLAMP_THRESHOLD) {
        /* Comment from original mentioned 0–220; we preserve only the integral change */
        integral = 10.0;
    }

    /* Map to analog track output with original gating */
    output_atrk = (double)map_output_to_atrk(output, Ain_V_bat);

    return (float)output_atrk;
}
