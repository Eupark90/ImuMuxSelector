# ImuMuxSelector

Arduino/PlatformIO library for controlling a **CD74HC154 4-to-16 decoder** as a chip-select multiplexer in multi-sensor SPI arrays.

**CD74HC154 4-to-16 디코더**를 SPI 다중 센서 배열의 칩 셀렉트 멀티플렉서로 제어하기 위한 Arduino/PlatformIO 라이브러리입니다.

---

## Overview / 개요

When multiple SPI sensors share a single bus, each sensor needs its own chip-select (CS) line. A CD74HC154 4-to-16 decoder reduces 16 individual CS lines down to 4 address pins plus 1 enable pin — saving 11 GPIO pins on the host MCU.

This library wraps all decoder control logic so your application only needs to call `selectSensor(index)` before each SPI transaction.

여러 SPI 센서가 하나의 버스를 공유할 때, 각 센서는 개별 칩 셀렉트(CS) 핀이 필요합니다. CD74HC154 4-to-16 디코더를 사용하면 16개의 CS 라인을 주소 핀 4개와 인에이블 핀 1개로 줄일 수 있어 MCU의 GPIO를 11개 절약할 수 있습니다.

이 라이브러리는 디코더 제어 로직을 캡슐화하여, 애플리케이션에서는 SPI 트랜잭션 전에 `selectSensor(index)`만 호출하면 됩니다.

---

## Hardware / 하드웨어

### Required IC / 필요 IC

- **CD74HC154** — 4-to-16 line decoder/demultiplexer (active-low outputs)

### Wiring / 배선

| Teensy pin | CD74HC154 pin | Function            | 기능                  |
|:----------:|:-------------:|---------------------|-----------------------|
| any GPIO   | A0 (pin 20)   | Address bit 0 (LSB) | 주소 비트 0 (최하위)  |
| any GPIO   | A1 (pin 21)   | Address bit 1       | 주소 비트 1           |
| any GPIO   | A2 (pin 22)   | Address bit 2       | 주소 비트 2           |
| any GPIO   | A3 (pin 23)   | Address bit 3 (MSB) | 주소 비트 3 (최상위)  |
| any GPIO   | ~G1 / ~G2     | Global enable (active LOW) | 전체 인에이블 (LOW 활성) |
| 3.3 V      | VCC           | Power               | 전원                  |
| GND        | GND           | Ground              | 접지                  |

Decoder outputs `Y0`–`Y15` connect to the individual sensor CS pins.  
All sensor SPI lines (SCK, MOSI, MISO) are wired in parallel on a shared bus.

디코더 출력 `Y0`–`Y15`는 각 센서의 CS 핀에 연결합니다.  
모든 센서의 SPI 라인(SCK, MOSI, MISO)은 공유 버스에 병렬로 연결합니다.

> **Signal levels / 신호 레벨:** CD74HC154 is compatible with both 3.3 V and 5 V logic. Sensor CS pins are active-low — the selected output is pulled LOW, all others remain HIGH.  
> CD74HC154는 3.3 V 및 5 V 로직 모두 호환됩니다. 선택된 출력만 LOW가 되고 나머지는 HIGH를 유지합니다.

### Example pin assignment (Teensy 4.0) / 핀 배정 예시

```cpp
ImuMuxSelector::Pins kMuxPins = {
    .a0     = 9,
    .a1     = 8,
    .a2     = 7,
    .a3     = 6,
    .enable = 5,
};
```

---

## Installation / 설치

### PlatformIO

Copy the `ImuMuxSelector` folder into your project's `lib/` directory.  
`ImuMuxSelector` 폴더를 프로젝트의 `lib/` 디렉토리에 복사합니다.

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
PlatformIO는 `lib/` 하위의 라이브러리를 자동으로 인식합니다. `platformio.ini` 수정이 필요하지 않습니다.

### Arduino IDE

Copy the `ImuMuxSelector` folder into your Arduino `libraries/` directory and restart the IDE.  
`ImuMuxSelector` 폴더를 Arduino `libraries/` 디렉토리에 복사하고 IDE를 재시작합니다.

---

## API Reference / API 레퍼런스

### Constructor / 생성자

```cpp
ImuMuxSelector(ImuMuxSelector::Pins pins, uint8_t sensorCount, bool reverseChannelOrder = false)
```

| Parameter            | Type      | Description                                                                 | 설명                                                         |
|----------------------|-----------|-----------------------------------------------------------------------------|--------------------------------------------------------------|
| `pins`               | `Pins`    | Struct with `a0`, `a1`, `a2`, `a3`, `enable` GPIO pin numbers              | `a0`~`a3`, `enable` GPIO 핀 번호를 담은 구조체              |
| `sensorCount`        | `uint8_t` | Number of sensors connected (used only for reverse-order mapping)           | 연결된 센서 수 (역방향 매핑에만 사용)                        |
| `reverseChannelOrder`| `bool`    | If `true`, logical index 0 maps to the highest physical channel (optional)  | `true`이면 논리 인덱스 0이 가장 높은 물리 채널에 매핑됨      |

### Methods / 메서드

| Method | Description | 설명 |
|--------|-------------|------|
| `begin()` | Set all decoder pins as outputs and assert disable state. Call once in `setup()`. | 디코더 핀을 출력으로 설정하고 비활성 상태로 초기화. `setup()`에서 한 번 호출. |
| `selectSensor(index)` | Enable the decoder and select the output channel for `index`. Call before each SPI transaction. | 디코더를 활성화하고 `index`에 해당하는 출력 채널을 선택. SPI 트랜잭션 전에 호출. |
| `disableAll()` | Pull the enable pin HIGH to de-assert all decoder outputs. Call after each SPI transaction. | 인에이블 핀을 HIGH로 설정하여 모든 출력을 비활성화. SPI 트랜잭션 후에 호출. |
| `sensorIndexToMuxChannel(index)` | Returns the physical mux channel for a logical sensor index. | 논리 센서 인덱스에 해당하는 물리 채널 번호를 반환. |
| `sensorCount()` | Returns the configured sensor count. | 설정된 센서 수를 반환. |
| `reverseChannelOrder()` | Returns the configured channel order setting. | 설정된 채널 순서 방향을 반환. |

### `Pins` struct / 구조체

```cpp
struct ImuMuxSelector::Pins {
    uint8_t a0;      // Address bit 0 / 주소 비트 0
    uint8_t a1;      // Address bit 1 / 주소 비트 1
    uint8_t a2;      // Address bit 2 / 주소 비트 2
    uint8_t a3;      // Address bit 3 / 주소 비트 3
    uint8_t enable;  // Global enable (~G), active LOW / 전체 인에이블, LOW 활성
};
```

---

## Usage / 사용 예시

### Basic usage / 기본 사용법

```cpp
#include <ImuMuxSelector.h>
#include <SPI.h>

ImuMuxSelector mux(
    {.a0 = 9, .a1 = 8, .a2 = 7, .a3 = 6, .enable = 5},
    16    // 16 sensors / 16개 센서
);

void setup() {
    SPI.begin();
    mux.begin();   // configure decoder pins / 디코더 핀 초기화
}

void loop() {
    // Select sensor 3, perform SPI transaction, then release
    // 센서 3 선택 후 SPI 통신, 완료 후 해제
    mux.selectSensor(3);
    SPI.transfer(/* ... */);
    mux.disableAll();
}
```

### Reading 16 sensors in sequence / 16개 센서 순차 읽기

```cpp
SPISettings spiSettings(8000000, MSBFIRST, SPI_MODE3);

for (uint8_t i = 0; i < 16; i++) {
    SPI.beginTransaction(spiSettings);
    mux.selectSensor(i);

    // your SPI read here / SPI 읽기 수행
    uint8_t result = SPI.transfer(0x00);

    mux.disableAll();
    SPI.endTransaction();
}
```

### Inverted board wiring (recommended pattern) / 배선이 역방향인 경우 (권장 패턴)

If the board wiring connects MUX Y0 to the sensor labeled "15" and Y15 to the sensor labeled "0" (a common result of mirrored connector footprints), keep the library in basic mode and handle the mapping explicitly in the application. This keeps the library simple and makes the mapping clearly visible in your code.

보드 배선이 MUX Y0을 15번 센서에, Y15를 0번 센서에 연결하는 역방향 구조인 경우(미러링된 커넥터 풋프린트에서 흔히 발생), 라이브러리는 기본 모드로 유지하고 채널 매핑을 애플리케이션에서 명시적으로 처리하는 것을 권장합니다. 라이브러리를 단순하게 유지하고 매핑 의도를 코드에서 명확하게 표현할 수 있습니다.

```cpp
constexpr uint8_t SENSOR_COUNT = 16;

// Basic mode — library passes the index straight to the decoder.
// 기본 모드 — 라이브러리가 인덱스를 디코더에 그대로 전달합니다.
ImuMuxSelector mux(
    {.a0 = 9, .a1 = 8, .a2 = 7, .a3 = 6, .enable = 5},
    SENSOR_COUNT
    // reverseChannelOrder defaults to false / 기본값 false
);

// Application-level mapping: logical sensor N → MUX channel (15 - N)
// 애플리케이션 레벨 매핑: 논리 센서 N → MUX 채널 (15 - N)
inline uint8_t toMuxChannel(uint8_t sensorIndex) {
    return (SENSOR_COUNT - 1) - sensorIndex;
}

SPISettings spiSettings(8000000, MSBFIRST, SPI_MODE3);

// Iterate by logical sensor index; data[i] = sensor labeled i on the board.
// 논리 센서 인덱스로 순회; data[i]는 보드에 i로 표시된 센서의 데이터입니다.
for (uint8_t i = 0; i < SENSOR_COUNT; i++) {
    SPI.beginTransaction(spiSettings);
    mux.selectSensor(toMuxChannel(i));  // compensate for inverted wiring / 역방향 배선 보정

    uint8_t result = SPI.transfer(0x00);

    mux.disableAll();
    SPI.endTransaction();
}
```

> **Why not use `reverseChannelOrder = true`? / `reverseChannelOrder = true`를 쓰지 않는 이유?**  
> The built-in reverse option works for simple cases, but handling the mapping in the application gives you full control — especially when the mapping is non-trivial or when you need to store results at specific indices independently of the MUX selection order.  
> 내장 역방향 옵션은 단순한 경우에 동작하지만, 애플리케이션에서 매핑을 처리하면 완전한 제어권을 가질 수 있습니다. 특히 매핑이 단순하지 않거나 MUX 선택 순서와 무관하게 특정 인덱스에 결과를 저장해야 할 때 유용합니다.

---

## Design notes / 설계 참고사항

- **Transport-agnostic / 전송 방식 독립적:** The library only drives decoder GPIO pins. SPI (or I2C, UART) logic stays entirely in your application.  
  이 라이브러리는 디코더 GPIO 핀만 제어합니다. SPI(또는 I2C, UART) 통신 로직은 애플리케이션에 위임합니다.

- **`digitalWriteFast()`:** Uses Teensy's fast GPIO write for minimal CS switching overhead.  
  CS 전환 오버헤드를 최소화하기 위해 Teensy의 고속 GPIO 쓰기를 사용합니다.

- **Settle delays / 안정화 지연:** 1 µs is inserted before and after asserting the enable line to allow decoder outputs to stabilize.  
  인에이블 라인 활성화 전후에 1 µs 지연을 삽입하여 디코더 출력이 안정화되도록 합니다.

- **Thread safety / 스레드 안전성:** Not thread-safe. Do not call from multiple tasks or ISRs without external locking.  
  스레드 안전하지 않습니다. 외부 잠금 없이 여러 태스크나 ISR에서 동시에 호출하지 마십시오.

---

## Compatibility / 호환성

| Framework  | Supported / 지원 여부 |
|------------|-----------------------|
| Arduino    | Yes / 지원            |
| PlatformIO | Yes / 지원            |

| MCU family              | Notes / 비고                                                                                   |
|-------------------------|-----------------------------------------------------------------------------------------------|
| Teensy 4.x              | Primary target; `digitalWriteFast()` available / 주요 대상 보드, `digitalWriteFast()` 사용 가능 |
| Other Arduino MCUs      | Compatible; `digitalWriteFast()` falls back to `digitalWrite()` / 호환 가능, `digitalWrite()`로 대체 동작 |
