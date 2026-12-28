## Weather Display
My parents have had the same weather display for 15 years. I’m building its replacement with a couple goals in mind, make it last long, make it accurate enough and put infomration that is actually helpful and viewable, whithout being too loud.

[Full model](#full-model) · [PCB](#pcb-and-schematic) · [Wiring diagram](#wiring-diagram) · [Build journal](JOURNAL.md) · [Arduino sketch](Firmware/WeatherDisplay.ino) · [Schematic](Hardware/Schematic/Schematic.pdf) · [PCB files](Hardware/KiCAD/) · [Enclosure](Hardware/CAD/) · [Parts and costs](BOM.csv)

## Full model

[![FreeCAD project view from the December 26 build journal](https://fabricate.hackclub-assets.com/261ddf13aeee38a0604a3c11f418a1937f1c5c6ba415aec00f53e0c13f2465c8/image-png/Screenshot%202026-12-26%20230621.png)](https://fabricate.hackclub-assets.com/261ddf13aeee38a0604a3c11f418a1937f1c5c6ba415aec00f53e0c13f2465c8/image-png/Screenshot%202026-12-26%20230621.png)

## Second CAD view and rear panel

[![Second view of the WeatherDisplay CAD project](https://fabricate.hackclub-assets.com/84e87c4be47d584535ddaddac66f3937b058ed8a634eee43ff05e4bef05102cb/image-png/Screenshot%202026-12-26%20230630.png)](https://fabricate.hackclub-assets.com/84e87c4be47d584535ddaddac66f3937b058ed8a634eee43ff05e4bef05102cb/image-png/Screenshot%202026-12-26%20230630.png)

The two honeycomb grilles line up with the speakers. The slots between them let air through the rear panel.

[FreeCAD source](Hardware/CAD/WeatherDisplay-Max-Final.FCStd) · [Complete STEP assembly](Hardware/CAD/WeatherDisplay-Checked.step)


## Using the display

| Action | What happens |
| --- | --- |
| Walk up to the display | The radar detects presence and the backlight fades up to the saved brightness. |
| Tap a dimmed screen | The first touch wakes the display and leaves the settings alone. |
| Tap while the screen is awake | Both temperatures switch between °F and °C. |
| Hold for 0.8 seconds while awake | The display cycles to the next of four brightness levels. |
| Leave the room | After 30 seconds without a touch or presence signal, the backlight fades to a low idle level. |

The ESP32 saves the temperature unit and brightness between restarts. All controls use the touchscreen.

## Where the readings come from

The AHT20 measures the air inside the house. For the outdoor reading, I use the latest observation from [National Weather Service station KBDR](https://api.weather.gov/stations/KBDR/observations/latest) near Bridgeport, Connecticut. That saves me from running a sensor cable outside or maintaining a second battery-powered device. The tradeoff is that the temperature at the station can differ from the temperature in our yard.

```mermaid
flowchart TD
    air["Indoor temperature and humidity"] --> aht["AHT20"]
    aht -->|I²C| mcu["ESP32-S3-Zero"]
    nws["NWS station KBDR"] -->|HTTPS| task["Weather task"]
    task -->|Latest reading| mcu
    ntp["Network time"] --> mcu
    touch["Capacitive touch"] -->|I²C| mcu
    radar["Presence radar"] -->|OUT| mcu
    mcu -->|SPI| lcd["4-inch LCD"]
    mcu -->|PWM| light["Backlight"]
```

The sketch reads the indoor sensor every **5 seconds** and requests outdoor conditions every **10 minutes**. A separate FreeRTOS task handles the network request so a slow download doesn’t block touch input. It passes the latest successful reading to the display through a one-item queue.


## Hardware

| Component | Role | PCB connection |
| --- | --- | --- |
| ESP32-S3-Zero | Runs the display and connects to Wi-Fi | J1 and J2 |
| MSP4031 4-inch LCD, ST7796S and FT6336U | 480 × 320 display with capacitive touch | J4 |
| AHT20 breakout | Indoor temperature and relative humidity | J3 |
| LD2410C radar | Digital presence signal for dimming | J5 |
| MAX98357A amplifier and two speakers | Optional hardware for future audio | J6 through J9 |

The weather interface works independently of the audio hardware.
Check the following table and the [schematic](Hardware/Schematic/Schematic.pdf) when gathering parts for a complete build.

### Through-hole parts

I switched the resistor and capacitors to through-hole footprints so I could use parts I already had and solder them by hand.

| Reference | Quantity | Value and type | Body size | Lead spacing |
| --- | ---: | --- | --- | ---: |
| R3 | 1 | 4.7 kΩ axial resistor | 6.3 × Ø 2.5 mm | 10.16 mm |
| C1 | 1 | 100 µF, 10 V electrolytic | Ø 6.3 mm | 2.50 mm |
| C2–C4 | 3 | 100 nF ceramic, marked `104` | 5 × 2.5 mm | 5.00 mm |
| C5, C6 | 2 | 10 µF radial electrolytic | Ø 5 mm | 2.00 mm |

C1 and C6 have their positive leads on 5 V. C5 has its positive lead on 3.3 V. All three negative leads go to ground. Match the positive lead to the **+** on the PCB.

## PCB and schematic

| Display side | Component side |
| --- | --- |
| [![PCB front with the 14-pin LCD socket footprint and four mounting holes](Images/PCB-Front.png)](Images/PCB-Front.png) | [![PCB back with through-hole resistor and capacitor footprints and module headers](Images/PCB-Back.png)](Images/PCB-Back.png) |
| J4 connects to the screen. | J1 and J2 hold the ESP32 with its USB-C port at the top. |

<details>
<summary><strong>Earlier KiCad screenshots and the switch to through-hole parts</strong></summary>

I originally laid out R3 and five of the capacitors as surface-mount parts. When I checked what I had on hand, most of my parts had leads. I changed those six footprints and kept the connector positions and mounting holes in place.

| Original front | Original back |
| --- | --- |
| ![First KiCad 3D view of the display socket](Images/First-PCB-Front.webp) | ![First KiCad 3D view showing the original surface-mount parts](Images/First-PCB-Back.webp) |

</details>

### Schematic

[![WeatherDisplay schematic showing the ESP32 headers, touchscreen, sensors and optional amplifier](Images/Schematic.png)](Hardware/Schematic/Schematic.pdf)

[Open the schematic PDF for readable net labels](Hardware/Schematic/Schematic.pdf) · [Edit the schematic in KiCad](Hardware/KiCAD/weather_display.kicad_sch)

## Wiring diagram

The carrier routes these signals through the PCB. Use the diagram to orient the modules and check cables. Signal labels use **ESP32 GPIO numbers**. Labels marked “Pin” refer to the connector. The table below uses **connector pin numbers**, starting at the square pad on each header.

```mermaid
flowchart TD
    esp["ESP32-S3-Zero · J1 and J2"]
    esp <-->|"SDA 1 · SCL 2"| sensor["J3 · AHT20"]
    esp -->|"SCK 13 · MOSI 11 · CS 10"| lcd["J4 · ST7796S LCD"]
    esp -->|"DC 9 · Backlight 12"| lcd
    esp -->|"Reset 7"| reset["J4 · Shared reset"]
    reset -->|"Pin 4"| lcd
    reset -->|"Pin 11"| touch["J4 · FT6336U touch"]
    esp <-->|"SDA 4 · SCL 5"| touch
    radar["J5 · LD2410C OUT"] -->|"Pin 3"| resistor["R3 · 4.7 kΩ"]
    resistor -->|"GPIO 44"| esp
```

| Header | Power | Ground | Signal pins |
| --- | --- | --- | --- |
| J3 · Indoor sensor | Pin 3 · 3.3 V | 4 | 1 SCL, 2 SDA |
| J4 · LCD | Pin 1 · 3.3 V | 2 | 3 CS, 4 reset, 5 DC, 6 MOSI, 7 SCK, 8 backlight |
| J4 · Touch | Shared with LCD | Shared with LCD | 10 SCL, 11 reset, 12 SDA |
| J5 · Radar | Pin 5 · 5 V | 4 | 3 OUT through R3 |
| J6 · Optional amplifier | Pin 7 · 5 V | 6 | 1 LRC, 2 BCLK, 3 DIN |

Leave J4 pins 9, 13 and 14, J5 pins 1 and 2, and J6 pins 4 and 5 unconnected. Check the pin order on the actual breakout before plugging it in.

<details>
<summary><strong>Optional speaker wiring</strong></summary>

The MAX98357A plugs into J6. BCLK uses GPIO 6, LRC uses GPIO 8 and DIN uses GPIO 43. Connect the amplifier’s speaker output to J9. The board connects J7 pin 2 to J8 pin 1, putting the two speakers in series.

```mermaid
flowchart LR
    a["J9 pin 1 · OUT+"] ---|"J7 pin 1"| s1["Speaker 1"]
    s1 ---|"J7 pin 2 to J8 pin 1"| s2["Speaker 2"]
    s2 ---|"J8 pin 2"| b["J9 pin 2 · OUT−"]
```

Connect each speaker’s positive lead to pin 1 and its negative lead to pin 2. Keep both amplifier outputs isolated from ground. Audio playback is still planned.

</details>



## Building the display

### Fitting

Dry fit all compoents together. Make suer the whole thing can work by ites self beofre makign the case and the extra items, once proven that everything works as intended move onto the next step.

### Print and assemble

| Printable file | Quantity | Purpose |
| --- | ---: | --- |
| [Fit-test.stl](Hardware/CAD/Fit-test.stl) | 1 | Check the fit before printing the full case |
| [Case-Front.stl](Hardware/CAD/Case-Front.stl) | 1 | Holds the display |
| [Case-Back.stl](Hardware/CAD/Case-Back.stl) | 1 | Closes the enclosure and provides speaker grilles |
| [Spacer-11mm.stl](Hardware/CAD/Spacer-11mm.stl) | 4 | Sets the spacing between the screen and PCB |
| [Cradle.stl](Hardware/CAD/Cradle.stl) | 1 | Tilts the display toward the viewer |

Solder the resistor and small capacitors first. Fit the 14-pin display socket on the front and the other modules on the back. Orient the ESP32’s USB-C port toward the top edge. Check the AHT20 cable against J3’s pin order of **SCL, SDA, 3.3 V, GND** from pin 1.

Trim the leads so they clear the LCD. Test the electronics with the case open before fitting the rear panel. Keep the AHT20 exposed to room air and away from the heat of the display and ESP32.

## Firmware setup

The [Arduino sketch](Firmware/WeatherDisplay.ino) targets the ESP32-S3-Zero. Its current defaults use US Eastern time, Fahrenheit and brightness level 2 of 4.

1. Install Arduino IDE and the **esp32 by Espressif Systems** board package, version 3.x. The sketch uses the 3.x `ledcAttach()` backlight API.
2. In Library Manager, install **GFX Library for Arduino** by Moon On Our Nation, **Adafruit AHTX0** and **ArduinoJson 7**. Accept the Adafruit dependencies when prompted.
3. Open `Firmware/WeatherDisplay.ino`. If the IDE asks to create a matching sketch folder, let it create a local `WeatherDisplay` folder.
4. Set `WIFI_NAME` and `WIFI_PASSWORD` in your local copy. Keep the placeholders in any public commit.
5. Select the ESP32-S3 board profile and USB port that match your module. Verify the sketch, upload it and open Serial Monitor at **115200 baud**.

### Use a different weather station

Change `WEATHER_URL` near the top of the sketch to the latest observation endpoint for your preferred US station. The default configuration is shown below. This is to corroborate the information that the temperature sensor is giving you

```cpp
const char* WEATHER_URL =
  "https://api.weather.gov/stations/KBDR/observations/latest";

const char* TIME_ZONE =
  "EST5EDT,M3.2.0/2,M11.1.0/2";
```

Also change the literal `"Bridgeport"` in `updateScreen()`. The city label is hardcoded separately from the station URL. Adjust `TIME_ZONE` if needed. The weather task waits for Wi-Fi and a valid network clock before making its first HTTPS request.

<details>
<summary><strong>GPIO reference</strong></summary>

These are the ESP32 GPIO numbers defined in the sketch. Use the [schematic](Hardware/Schematic/Schematic.pdf) to check connector positions.

| Device | Signal | GPIO |
| --- | --- | --- |
| AHT20 | SDA / SCL | 1 / 2 |
| FT6336U touch | SDA / SCL | 4 / 5 |
| LCD and touch | Shared reset | 7 |
| LCD | DC / CS | 9 / 10 |
| LCD | MOSI / SCK | 11 / 13 |
| LCD | Backlight PWM | 12 |
| LD2410C | OUT through R3 | 44 |
| Optional audio | BCLK / LRC / DIN | 6 / 8 / 43 |

The AHT20 uses `Wire`. The touchscreen uses `Wire1` at address `0x38`. The radar uses its digital output only.

</details>

## First power-up

| What you see | What to check |
| --- | --- |
| `Sensor offline` | Check J3 power, cable orientation and the SDA/SCL lines. The sketch retries sensor initialization. |
| `Waiting for time` | Check Wi-Fi and access to the network time servers. Weather downloads also wait for the clock. |
| `Waiting for weather` | Open the station URL and confirm it reports a temperature. Check Serial Monitor for an HTTP error. |
| `Weather update overdue` | The last successful update was over 30 minutes ago. Check the station and network connection. |
| `Touchscreen not detected` in Serial Monitor | Check J4 orientation, the shared reset line and touch GPIOs 4 and 5. |
| The screen stays bright | Check whether the radar still detects someone. The 30-second timer starts after the last detection or touch. |
