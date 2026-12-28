#include "cooling.h"

cooling_state cooling_step(cooling_state state, double temp_k)
{
    if (temp_k != temp_k) {  /* only NaN differs from itself */
        return COOLING_HIGH;
    }
    switch (state) {
    case COOLING_LOW:
        return temp_k > 305.0 ? COOLING_MED : COOLING_LOW;
    case COOLING_MED:
        if (temp_k > 315.0) return COOLING_HIGH;
        if (temp_k < 295.0) return COOLING_LOW;
        return COOLING_MED;
    case COOLING_HIGH:
        return temp_k < 305.0 ? COOLING_MED : COOLING_HIGH;
    }
    return COOLING_HIGH;  /* corrupted state: cool as much as possible */
}

double cooling_flow(cooling_state state)
{
    switch (state) {
    case COOLING_LOW: return 0.05;
    case COOLING_MED: return 0.25;
    case COOLING_HIGH: return 0.50;
    }
    return 0.50;
}
