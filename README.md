# Smart Water Level Monitor

An overhead HC-SR04 measures the air gap above the water. As the jar fills, that gap shrinks. An ESP32 maps the reading to three LEDs and a pulsed buzzer.

<a href="demo.mp4"><img src="prototype.png" width="320" alt="Overhead sensor, water jar and amber indicator on the breadboard"></a>

[Watch or download the silent demo · 1 min 39 s](demo.mp4) · [Arduino sketch](WaterMonitor.ino)

**UNISIRAJ · BIT 4073 Microcontroller and Applications · June 2026**  
Two-student coursework project. The local Arduino sketch matches the code pictured in the project materials. The sketch file was renamed for clarity. The exact firmware flashed during filming is unconfirmed.

## Reading the demo

Around 0:10 the sensor is visible above the empty jar. Around 1:10 the red indicator is visible. Around 1:20 the jar contains more water and the amber indicator is visible. The silent recording does not establish the buzzer timing or exact water level.

## Behavior of the archived sketch

The sketch converts echo duration to distance using `duration_us × 0.0343 / 2`. Bounds are inclusive.

| Air gap | LED | Buzzer |
|---|---|---|
| 17–21 cm | Red | Off |
| 11–16 cm | Yellow | Off |
| 7–10 cm | Green | 2 kHz for 100 ms, then silent for at least 300 ms |
| All other readings | All off | Off |

## Reproduce in a simulator

Place WaterMonitor.ino in a folder named WaterMonitor and open it with Arduino IDE and ESP32 board support. Use a core that provides tone() and noTone(). Monitor at 115200 baud. For a Wokwi model, use the **sketch** column below. The report contains a different pin table.

| Signal | Sketch GPIO | Report table GPIO |
|---|---|---|
| Trigger | 5 | 13 |
| Echo | 18 | 12 |
| Red | 19 | 18 |
| Yellow | 21 | 19 |
| Green | 23 | 21 |
| Buzzer | 22 | 22 |

## What the evaluation covers

The report describes a percentage-based design with a separate overflow alert. It records five passing simulation cases at empty, 30%, 60%, 85% and 100%. The archived sketch uses centimetres and sounds the buzzer throughout the green band. Those simulation results cannot establish how this version behaves without a calibration mapping. No new board tests were run for this archive.

Try 19, 13 and 8 cm to exercise the three bands. Then try 16.5, 10.5 and 6 cm. All three should switch every output off. A missing echo also yields zero and turns the indicators off. These are code-derived expectations. A rising water level could silence the alert at the very top.

## Next experiment

Measure the gap at empty and full, then estimate fill height as `100 × (emptyGap − currentGap) / (emptyGap − fullGap)`. Validate the echo first and require emptyGap > fullGap. Use continuous bands with hysteresis to prevent flicker. Treat a lost echo as a fault and keep the high-level alert active above the full threshold. Test with recorded distances before claiming percentage accuracy. Height percentage represents volume percentage only for a uniform cross-section.
