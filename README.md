# battery-thermal-control

[![tests](https://github.com/ShreyasGaiki2409/battery-thermal-control/actions/workflows/tests.yml/badge.svg)](https://github.com/ShreyasGaiki2409/battery-thermal-control/actions/workflows/tests.yml)

Coolant pump control for an electric-vehicle battery: a Simulink/Simscape model from a university project, and its control logic rewritten in C with tests.

![Simulink model: battery, coolant loop, sensor table, state chart and backup switch](docs/model.png)

## The project

Project Lab Embedded Systems, TU Chemnitz, April to July 2026, team of three.

**My part:** the control logic in MATLAB/Simulink, building the sensor lookup table into the Simscape cooling model, and fixing the domain-mismatch and algebraic-loop errors. I also did the Scrum coordination. The sensor circuit was a teammate's work and isn't included here.

## Control logic

```mermaid
stateDiagram-v2
    [*] --> LOW
    LOW --> MED: above 305 K
    MED --> HIGH: above 315 K
    HIGH --> MED: below 305 K
    MED --> LOW: below 295 K
```

| State | Coolant flow |
|---|---|
| LOW | 0.05 kg/s |
| MED | 0.25 kg/s |
| HIGH | 0.50 kg/s |

The gaps between the "up" and "down" temperatures stop the pump from switching back and forth around one value.

The model also has a backup path: a lookup table turns temperature into a sensor voltage, and at 3 V a switch sets the flow to 1 kg/s without using the chart.

## C version

`src/cooling.c` has the same states, thresholds and flows as the chart. It adds one thing: an invalid reading selects full cooling.

```
make test    # 18 checks: every transition, exact thresholds, faults
make plot    # draws the figure below
```

![Demo: temperature rises, the pump steps up to HIGH, then back down to LOW](docs/demo.svg)

The figure uses a **simple made-up battery**, chosen so that every state is visited. It isn't a result of the Simscape model.

## What the model does and doesn't show

- In our saved 1,000-second run the battery cooled from 298 K to the 293 K coolant temperature, and the pump stayed in LOW. That run doesn't exercise MED or HIGH.
- With the saved values, the backup switch reaches 3 V at about 303 K, before the chart's first step at 305 K. The next step would be to raise that limit and simulate a heavier load.
- Nothing here was tested on a real battery or pump.

## Files

- `model/battery_cooling.slx`: the model, saved in MATLAB R2026a. It uses Simscape blocks (including the battery and thermal-liquid ones) and a Stateflow chart.
- `src`, `tests`, `tools`: the C version, its tests and the demo

The C version, tests and this page were made in December 2026 with AI coding assistants.

The MIT licence covers `src`, `tests` and `tools`. The model is team work, shared for reference.
