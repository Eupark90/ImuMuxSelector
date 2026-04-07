# ImuMuxSelector

Arduino/PlatformIO library for controlling a **CD74HC154 4-to-16 decoder** as a chip-select multiplexer in multi-sensor SPI arrays.

## Overview

When multiple SPI sensors share a single bus, each sensor needs its own chip-select (CS) line. A CD74HC154 4-to-16 decoder reduces 16 individual CS lines down to 4 address pins plus 1 enable pin — saving 11 GPIO pins on the host MCU.

This library wraps all decoder control logic so your application only needs to call `selectSensor(index)` before each SPI transaction.

## Hardware

### Required IC

- **CD74HC154** — 4-to-16 line decoder/demultiplexer (active-low outputs)

### Wiring

| Teensy pin | CD74HC154 pin | Function            |
|:----------:|:-------------:|---------------------|
| any GPIO   | A0 (pin 20)   | Address bit 0 (LSB) |
| any GPIO   | A1 (pin 21)   | Address bit 1       |
| any GPIO   | A2 (pin 22)   | Address bit 2       |
| any GPIO   | A3 (pin 23)   | Address bit 3 (MSB) |
| any GPIO   | ~G1 / ~G2     | Global enable (active LOW) |
| 3.3 V      | VCC           | Power               |
| GND        | GND           | Ground              |

Decoder outputs `Y0`–`Y15` connect to the individual sensor CS pins.  
All sensor SPI lines (SCK, MOSI, MISO) are wired in parallel on a shared bus.

> **Signal levels:** CD74HC154 is compatible with both 3.3 V and 5 V logic.  
> Sensor CS pins are active-low — the selected output is pulled LOW, all others remain HIGH.

### Example pin assignment (Teensy 4.0)

```cpp
ImuMuxSelector::Pins kMuxPins = {
    .a0     = 9,
    .a1     = 8,
    .a2     = 7,
    .a3     = 6,
    .enable = 5,
};
```

## Installation

### PlatformIO

Copy the `ImuMuxSelector` folder into your project's `lib/` directory:

```
your_project/
└── lib/
    └── ImuMuxSelector/
        ├── src/
        │   ├── ImuMuxSelector.h
        │   └── ImuMuxSelector.cpp
        ├── library.json
        └── library.properties
```

PlatformIO auto-discovers libraries under `lib/` — no `platformio.ini` changes needed.

### Arduino IDE

Copy the `ImuMuxSelector` folder into your Arduino `libraries/` directory and restart the IDE.

## API Reference

### Constructor

```cpp
ImuMuxSelector(ImuMuxSelector::Pins pins, uint8_t sensorCount, bool reverseChannelOrder = false)
```

| Parameter            | Type    | Description                                                                 |
|----------------------|---------|-----------------------------------------------------------------------------|
| `pins`               | `Pins`  | Struct with `a0`, `a1`, `a2`, `a3`, `enable` GPIO pin numbers              |
| `sensorCount`        | `uint8_t` | Number of sensors connected (used only for reverse-order mapping)         |
| `reverseChannelOrder`| `bool`  | If `true`, logical index 0 maps to the highest physical channel (optional) |

### Methods

| Method | Description |
|--------|-------------|
| `begin()` | Set all decoder pins as outputs and assert disable state. Call once in `setup()`. |
| `selectSensor(index)` | Enable the decoder and select the output channel for `index`. Call before each SPI transaction. |
| `disableAll()` | Pull the enable pin HIGH to de-assert all decoder outputs. Call after each SPI transaction. |
| `sensorIndexToMuxChannel(index)` | Returns the physical mux channel for a logical sensor index. |
| `sensorCount()` | Returns the configured sensor count. |
| `reverseChannelOrder()` | Returns the configured channel order setting. |

### `Pins` struct

```cpp
struct ImuMuxSelector::Pins {
    uint8_t a0;      // Address bit 0
    uint8_t a1;      // Address bit 1
    uint8_t a2;      // Address bit 2
    uint8_t a3;      // Address bit 3
    uint8_t enable;  // Global enable (~G), active LOW
};
```

## Usage

### Basic usage

```cpp
#include <ImuMuxSelector.h>
#include <SPI.h>

ImuMuxSelector mux(
    {.a0 = 9, .a1 = 8, .a2 = 7, .a3 = 6, .enable = 5},
    16    // 16 sensors
);

void setup() {
    SPI.begin();
    mux.begin();   // configure decoder pins
}

void loop() {
    // Select sensor 3, perform SPI transaction, then release
    mux.selectSensor(3);
    SPI.transfer(/* ... */);
    mux.disableAll();
}
```

### Reverse channel order

If your board's silkscreen numbering runs opposite to the decoder output order (common when connector pins are mirrored), pass `true` as the third constructor argument:

```cpp
ImuMuxSelector mux(
    {.a0 = 9, .a1 = 8, .a2 = 7, .a3 = 6, .enable = 5},
    16,
    true   // logical 0 → physical channel 15, logical 1 → 14, ...
);
```

### Reading 16 sensors in sequence

```cpp
SPISettings spiSettings(8000000, MSBFIRST, SPI_MODE3);

for (uint8_t i = 0; i < 16; i++) {
    SPI.beginTransaction(spiSettings);
    mux.selectSensor(i);

    // your SPI read here
    uint8_t result = SPI.transfer(0x00);

    mux.disableAll();
    SPI.endTransaction();
}
```

## Design notes

- **Transport-agnostic:** the library only drives decoder GPIO pins. SPI (or I2C, UART) logic stays entirely in your application.
- **`digitalWriteFast()`:** uses Teensy's fast GPIO write for minimal CS switching overhead.
- **Settle delays:** 1 µs is inserted before and after asserting the enable line to allow decoder outputs to stabilize before and after an SPI transaction.
- **Thread safety:** not thread-safe. Do not call from multiple tasks or ISRs without external locking.

## Compatibility

| Framework  | Supported |
|------------|-----------|
| Arduino    | Yes       |
| PlatformIO | Yes       |

| MCU family        | Notes                                              |
|-------------------|----------------------------------------------------|
| Teensy 4.x        | Primary target; `digitalWriteFast()` is available |
| Other Arduino MCUs | Compatible; `digitalWriteFast()` falls back to `digitalWrite()` on non-Teensy boards |
