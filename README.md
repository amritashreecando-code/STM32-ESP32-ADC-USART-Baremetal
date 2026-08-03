# STM32-ESP32-ADC-USART-Baremetal
Bare metal STM32L152RE samples  ADC values and transmits them via USART to ESP32-displayed on the Arduino serial monitor.No HAL used.
# STM32 + ESP32 ADC USART Bare Metal

## Description
STM32L152RE reads ADC values and transmits via USART 
to ESP32. Values displayed on Arduino Serial Monitor.
Entire STM32 side written in bare metal register-level C.
No HAL libraries used.

## Hardware Used
- STM32L152RE
- ESP32
- USB to UART converter

## Protocols Used
- USART
- ADC

## Tools
- STM32CubeIDE
- Docklight
- Arduino IDE (ESP8266 side)

- ## Challenges faced
- By default on the STM32L152RE Nucleo board, the PA2/PA3 
  pins (USART2 TX/RX) connected to the D0/D1 Arduino headers 
  are disconnected via solder bridges SB62 and SB63.

  Two solutions were considered:
1. Adding solder across SB62/SB63 — rejected as it 
   permanently alters the STM32 board
2. Using PA9/PA10 (USART1) via D8/D2 Arduino headers 
   instead — chosen as the non-destructive solution

    This required reconfiguring USART TX/RX pins in the 
    bare-metal register setup accordingly.
