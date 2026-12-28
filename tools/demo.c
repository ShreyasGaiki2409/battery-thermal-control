/* Drives the controller with a simple made-up battery so that every state is visited.
 * One heat capacity, cooling proportional to flow. The numbers are illustrative and are
 * NOT taken from the Simscape model. Prints CSV: time_s,temp_k,flow_kg_s */
#include <stdio.h>
#include "../src/cooling.h"

int main(void)
{
    const double heat_capacity = 20000.0;  /* J/K */
    const double cooling_per_flow = 400.0; /* W/K per kg/s */
    const double coolant_k = 293.15;
    double temp_k = 293.15;
    cooling_state state = COOLING_LOW;
    int t;

    puts("time_s,temp_k,flow_kg_s");
    for (t = 0; t <= 4000; t++) {
        double heat_w = t < 200 ? 100.0 : t < 1500 ? 3000.0 : t < 2700 ? 500.0 : 100.0;
        state = cooling_step(state, temp_k);
        if (t % 10 == 0) {
            printf("%d,%.2f,%.2f\n", t, temp_k, cooling_flow(state));
        }
        temp_k += (heat_w - cooling_per_flow * cooling_flow(state) * (temp_k - coolant_k)) / heat_capacity;
    }
    return 0;
}
