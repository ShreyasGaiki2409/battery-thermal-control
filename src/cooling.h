/* Three-level coolant pump controller with hysteresis.
 * Same states, thresholds and flow rates as the Stateflow chart in model/battery_cooling.slx. */
#ifndef COOLING_H
#define COOLING_H

typedef enum { COOLING_LOW = 0, COOLING_MED, COOLING_HIGH } cooling_state;

/* State after one sample. At most one level changes per call, as in the chart.
 * Added in this C version: an invalid reading (NaN) selects HIGH, the safe side for a battery. */
cooling_state cooling_step(cooling_state state, double temp_k);

/* Coolant mass flow for a state, in kg/s. */
double cooling_flow(cooling_state state);

#endif
