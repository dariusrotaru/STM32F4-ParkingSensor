# STM32F4 Parking Sensor with Ultrasonic Distance Measuring, LED & Buzzer Visual/Audio Interface

![C](https://img.shields.io/badge/C-A8B9CC?style=for-the-badge&logo=c&logoColor=white)
![STM32](https://img.shields.io/badge/STM32F4-Bare_Metal_Programming-03234B?style=for-the-badge)

Bare metal C project built on the STM32F4 MCU, showcasing GPIO, USART, State machine and sensor reading knowledge!

## Components Used
* µController: STM32F401 / STM32F411 board
* Sensors: 1x HC-SR04 ultrasonic distance sensor
* Outputs: 3x LEDs (Green, Yellow, Red), 1x Piezo buzzer
* Misc: Resistors, jumper wires, breadboard

## Schematic & Showcase

![Schematic](ParkingSensor-1.png)

[![VideoPresentation](https://img.youtube.com/vi/tiwF2cNzHlA/hqdefault.jpg)](https://www.youtube.com/embed/tiwF2cNzHlA)


## Code Structure

* `main.c`
  Main point of the program, runs the while(1) loop.

* `ultrasonic.c/h`
  Ultrasonic driver implementing: mostly based on Jack Purdum's example from Beginning C for Arduino, 2nd Edition book chapter 13.


* `timer.c/h`
  Timer utilities: Initialize TIM3 at 1 MHz for 1 us delays.

* `gpio.c/h`
  Gpio utilities: Initialize all the PBx timers and provide some helper functions to set and reset them.

* `uart.c/h`
  Very minimal UART driver for debugging values over serial and to showcase knowledge.

* `Makefile` or `project files`
  Build information if you intend to build this using STM32CubeIde

---

