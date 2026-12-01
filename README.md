# automatic-street-LDR

Automatic Street Light using Arduino UNO and LDR Sensor – Embedded Systems & IoT Beginner Project.

**Live simulation:** [Open the project in Wokwi](https://wokwi.com/projects/482119561330813953)

## About the project

A street light that switches itself **ON when it gets dark** and **OFF when there is enough light**, with no manual switch. An Arduino UNO reads the light level from an LDR (light dependent resistor) sensor module and turns an LED (the street light) on or off by comparing the reading with a threshold.

## Components

| Component | Qty | Purpose |
|---|---|---|
| Arduino UNO | 1 | Microcontroller |
| LDR (photoresistor) sensor module | 1 | Measures the surrounding light (pins: VCC, GND, AO) |
| Red LED | 1 | The street light |
| 220 Ω resistor | 1 | Limits the LED current |
| Jumper wires | – | Connections |

## Circuit connections

| From | To |
|---|---|
| LDR module VCC | Arduino 5V |
| LDR module GND | Arduino GND |
| LDR module AO | Arduino A2 |
| Arduino D12 | 220 Ω resistor, then LED anode (+) |
| LED cathode (–) | Arduino GND |

### Wiring diagram

~~~mermaid
flowchart LR
    subgraph LDR[LDR sensor module]
        VCC
        GND1[GND]
        AO
    end
    subgraph UNO[Arduino UNO]
        P5V[5V]
        PGND1[GND]
        PGND2[GND]
        A2
        D12
    end
    subgraph LIGHT[Street light]
        R[220 ohm resistor]
        LED[Red LED]
    end
    P5V --- VCC
    PGND1 --- GND1
    AO --- A2
    D12 --- R
    R --- LED
    LED --- PGND2
~~~

## How it works

1. The Arduino reads the LDR module on **A2** with `analogRead()` (value from 0 to 1023).
2. On the LDR module used in the Wokwi simulation the reading is **high in the dark** and **low in bright light**.
3. If the reading is **above the threshold (420)** it is dark, so the LED on **D12** is turned ON. Otherwise the LED is turned OFF.
4. Every reading is printed to the Serial Monitor (9600 baud) so the threshold can be calibrated.

### Simulation results

| Light level (Wokwi LDR slider) | LDR reading | Street light |
|---|---|---|
| Dark (0.1 lux) | about 1014 | ON |
| Room light (500 lux) | about 250 | OFF |
| Bright daylight (66,000 lux) | about 10 | OFF |

## How to run

**In Wokwi**

1. Open the [Wokwi project](https://wokwi.com/projects/482119561330813953) and make sure the sketch is the same as `street_light.ino` from this repository.
2. Press the green **Start** button.
3. Click the LDR sensor and move the **Illumination (lux)** slider to simulate day and night.
4. Open the Serial Monitor to see the live LDR readings.

**On real hardware**

1. Wire the circuit as shown in the table above.
2. Open `street_light.ino` in the Arduino IDE, select **Arduino UNO** and upload.
3. Open the Serial Monitor at **9600 baud**, cover the sensor and check that the LED turns on.

## Calibration

- Watch the readings in the Serial Monitor in daylight and in darkness, then set `lightThreshold` between the two values.
- If the LED turns on in daylight and off at night, your LDR module works the other way round. Change `>` to `<` in the `if` condition.

## Repository structure

| File | Description |
|---|---|
| `street_light.ino` | Arduino sketch |
| `README.md` | Project documentation |

## Future improvements

- Smooth dimming of the light with PWM (use a PWM pin such as 3, 5, 6, 9, 10 or 11).
- Drive a real lamp through a relay module.
- Add hysteresis so the light does not flicker around the threshold.
- Control many street lights from one controller.

## Author

Made by [bharathmunakala332-lab](https://github.com/bharathmunakala332-lab).
