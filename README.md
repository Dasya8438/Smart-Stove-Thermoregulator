# 🔥 Smart Stove Thermoregulator

A smart thermoregulator for a stove with a water circuit, based on
**Arduino Uno R3**. The controller measures the stove temperature and
switches the fan on and off, regulating the draft to prevent the water
in the pipes from reaching 100 °C.

**Author:** Dastan Abdyldaev · **Group:** EEAIR-25

## The Problem

The main danger with a stove that has a water circuit is overheating. At
100 °C, the water in the pipes boils, pressure increases, and the pipes
or connections may be damaged. Usually, this has to be monitored
manually by regulating the air supply.

## The Idea

The fan blows air through the stove and directs it into the chimney,
thereby controlling the draft. More air makes the fuel burn more
intensely and heats the stove faster. Less air slows down the heating
process. The controller does this automatically.

## How It Works

  Temperature                Action
  -------------------------- -------------------------------------
  ≤ **30 °C** (`T_ON`)       The fan **turns on**
  From 30 to 60 °C           The fan maintains its current state
  ≥ **60 °C** (`T_OFF`)      The fan **turns off**
  Sensor is not responding   The fan **turns off** (safe mode)

Two thresholds (hysteresis) are used to prevent the fan from switching
on and off every second when the temperature is near a single threshold.
For more details, see [docs/how-it-works.md](docs/how-it-works.md).

## Wiring Diagram

![Wiring diagram](docs/images/wiring-diagram.png)

A detailed connection table is available in
[docs/wiring.md](docs/wiring.md).

## Project Structure

``` text
smart-stove-thermoregulator/
├── README.md
├── LICENSE
├── smart_stove/
│   └── smart_stove.ino        # Arduino firmware
└── docs/
    ├── components.md          # List of components and tools
    ├── wiring.md              # Wiring diagram
    ├── images/                # Diagram, prototype photos, simulation screenshots
    ├── how-it-works.md        # Algorithm and hysteresis
    └── troubleshooting.md     # Troubleshooting guide
```

## Quick Start

1.  Assemble the circuit according to [docs/wiring.md](docs/wiring.md).
2.  Install [Arduino IDE](https://www.arduino.cc/en/software).
3.  In *Tools → Manage Libraries*, install: `OneWire`,
    `DallasTemperature`, and `LiquidCrystal I2C` (by Frank de
    Brabander).
4.  Open `smart_stove/smart_stove.ino`, select the **Arduino Uno** board
    and the correct port.
5.  Click **Upload**. Open the Serial Monitor at 9600 baud to view the
    temperature.

## Configuration

The thresholds can be changed at the beginning of the `smart_stove.ino`
file:

``` cpp
const float T_ON  = 30.0;  // Turn the fan on when T <= 30
const float T_OFF = 60.0;  // Turn the fan off when T >= 60
```

Recommended ranges: `T_ON` 25--35 °C, `T_OFF` 55--65 °C.

## Simulation

The control logic was tested in a 3D model: the stove heats up, the
sensor sends the temperature readings, and the Arduino switches the fan
on through a driver. In the simulation, you can change the turn-on and
turn-off thresholds, the simulation speed, and the fire intensity.

## ⚠️ Safety

This is an auxiliary automation system, not a replacement for the
heating system's built-in safety devices. A stove with a water circuit
must be equipped with a mechanical pressure relief valve and other
safety devices as required by the manufacturer. Use a sensor with a
heat-resistant cable, and do not place the electronics right next to hot
surfaces.

## Future Improvements

-   Emergency response when the temperature approaches 90--100 °C
-   Potentiometers for manual threshold adjustment
-   An alarm (LED or buzzer)

## License

MIT -- see the [LICENSE](LICENSE) file.
