# STM32 + ESP32 IoT Data Logger (Bare-Metal ADC → USART → Wi-Fi → ThingSpeak)

A two-board IoT data logger. A **bare-metal STM32L152RE** (register-level C, no HAL) reads a potentiometer with its 12-bit ADC and sends each reading over USART to an **ESP32**, which uploads the values to the **ThingSpeak** cloud over Wi-Fi for live graphing.

## System overview

```
Potentiometer → PA0 (ADC1, channel 0, 12-bit)
   STM32L152RE: ADC → sprintf "2047\r\n" → USART1 TX (PA9)
        │  UART, 9600 baud, 8N1
        ▼
   ESP32: Serial2 RX (GPIO16) → readStringUntil('\n') → trim() → toInt()
        │  Wi-Fi (station mode) → HTTP GET
        ▼
   ThingSpeak channel (field1) → live graph
```

## Hardware

| Component | Details |
|---|---|
| NUCLEO-L152RE | STM32L152RE (ARM Cortex-M3) |
| ESP32 dev board | Wi-Fi, programmed with Arduino IDE |
| Potentiometer | wiper → PA0, ends → 3.3 V and GND |

### Wiring

| STM32 (Nucleo) | ESP32 |
|---|---|
| PA9 (D8), USART1 TX | GPIO16 (Serial2 RX) |
| GND | GND (common ground is required) |

## STM32 side (bare-metal, STM32CubeIDE)

- **ADC1, channel 0 (PA0):** 12-bit resolution, 48-cycle sampling time, single-channel sequence, continuous conversion started with SWSTART
- **Read:** polls the EOC flag, reads ADC_DR, masks to 12 bits (`& 0xFFF`, range 0–4095)
- **Format:** converts each reading to ASCII text with `sprintf`, e.g. `"2047\r\n"`
- **USART1 (PA9):** 9600 baud, 8N1, sends the string byte by byte
- All peripherals configured directly through RCC, GPIO, ADC and USART registers (no HAL)

| File | Purpose |
|---|---|
| `main.c` | initialisation and main loop |
| `adc.c / adc.h` | ADC driver and sample-and-transmit function |
| `usart.c / usart.h` | USART driver |
| `gpio.c / gpio.h` | GPIO configuration |
| `base.h` | register base addresses and definitions |

## ESP32 side (Arduino IDE)

Sketch: `ESP32_Thingspeak/ESP32_Thingspeak.ino`

- Joins Wi-Fi and prints its DHCP-assigned IP address
- Reads each line from the STM32 on **Serial2 (9600 baud, RX = GPIO16)**, strips `\r`, converts it to an integer
- Uploads to ThingSpeak with **HTTPClient** using an HTTP GET request:
  `http://api.thingspeak.com/update?api_key=<WRITE_KEY>&field1=<value>`
- Respects ThingSpeak's free-tier limit (**one update per 15 s**); readings in between are printed to the Serial Monitor
- Prints the HTTP response code (200 = request accepted)

### Setup
1. Create a ThingSpeak channel with one field and copy its **Write API Key**.
2. In the sketch, replace `YOUR_WIFI_NAME`, `YOUR_WIFI_PASSWORD` and `YOUR_WRITE_API_KEY` with your own values (the ESP32 supports **2.4 GHz** Wi-Fi only).
3. Upload to the ESP32 and open the Serial Monitor at **115200 baud**.
4. Build and flash the STM32 project from STM32CubeIDE, then turn the potentiometer and watch the ThingSpeak graph update.

## Tools
- STM32CubeIDE
- Docklight (serial terminal, used to verify the STM32 output)
- Arduino IDE (ESP32 side)

## Challenges faced

By default on the NUCLEO-L152RE board, the PA2/PA3 pins (USART2 TX/RX) are **disconnected from the D0/D1 Arduino headers** by solder bridges **SB62 and SB63** (USART2 is routed to the ST-LINK virtual COM port instead).

Two solutions were considered:
1. **Adding solder across SB62/SB63:** rejected, as it permanently alters the board
2. **Using PA9/PA10 (USART1) via the D8/D2 Arduino headers instead:** chosen as the non-destructive solution

This required reconfiguring the USART TX/RX pins and peripheral in the bare-metal register setup accordingly.

## Possible improvements
- Replace the busy-wait delay with a **SysTick/timer-based** delay for accurate sampling intervals
- Check ThingSpeak's response body (entry ID; `0` means not stored) in addition to the HTTP status code
- Validate received values (0–4095) on the ESP32 before uploading

## Author
Iman Chakraborty · [LinkedIn]https://www.linkedin.com/in/iman-c-8a4802385/
