#include <math.h>
#include <stdio.h>
#include "../src/cooling.h"

static int checks, failures;
#define CHECK(cond) do { checks++; if (!(cond)) { failures++; \
    printf("FAIL line %d: %s\n", __LINE__, #cond); } } while (0)

int main(void)
{
    /* every transition, and the exact threshold where nothing may happen yet */
    CHECK(cooling_step(COOLING_LOW, 305.0) == COOLING_LOW);
    CHECK(cooling_step(COOLING_LOW, 305.1) == COOLING_MED);
    CHECK(cooling_step(COOLING_MED, 315.0) == COOLING_MED);
    CHECK(cooling_step(COOLING_MED, 315.1) == COOLING_HIGH);
    CHECK(cooling_step(COOLING_HIGH, 305.0) == COOLING_HIGH);
    CHECK(cooling_step(COOLING_HIGH, 304.9) == COOLING_MED);
    CHECK(cooling_step(COOLING_MED, 295.0) == COOLING_MED);
    CHECK(cooling_step(COOLING_MED, 294.9) == COOLING_LOW);

    /* hysteresis: at 300 K the pump keeps whichever level it had */
    CHECK(cooling_step(COOLING_LOW, 300.0) == COOLING_LOW);
    CHECK(cooling_step(COOLING_MED, 300.0) == COOLING_MED);
    CHECK(cooling_step(COOLING_HIGH, 310.0) == COOLING_HIGH);

    /* one level per sample, even after a jump */
    CHECK(cooling_step(COOLING_LOW, 400.0) == COOLING_MED);
    CHECK(cooling_step(COOLING_HIGH, 200.0) == COOLING_MED);

    /* faults select full cooling */
    CHECK(cooling_step(COOLING_LOW, NAN) == COOLING_HIGH);
    CHECK(cooling_step((cooling_state)7, 300.0) == COOLING_HIGH);

    CHECK(cooling_flow(COOLING_LOW) == 0.05);
    CHECK(cooling_flow(COOLING_MED) == 0.25);
    CHECK(cooling_flow(COOLING_HIGH) == 0.50);

    printf("%d checks, %d failed\n", checks, failures);
    return failures != 0;
}
