🇪🇸 [Leer en español](README.es.md)

ESP32 motion-based automation system that turns off lights and a fan in empty classrooms to cut electricity waste. Built at Universidad Privada de Santa Cruz de la Sierra (UPSA), Bolivia.

> **NOTE:** This project is a prototype, therefore it uses data and variables that allow for an easier demonstration of the prototype. **This is not a real life direct application program.**

> **Language note:** This project was built for UPSA in Bolivia. The code comments, variable names and LCD text are in Spanish because the system is meant to be used in Spanish-speaking classrooms.

## Problem

Lights, fans and air conditioners are often left on in empty classrooms because people forget to turn them off. Across the 100+ classrooms on the UPSA campus, this adds up to a significant and avoidable electricity cost.

## Solution

A PIR motion sensor watches the room. While it detects movement, a countdown timer keeps resetting. When nobody is detected and the timer reaches zero, the system automatically turns off the LEDs (simulating classroom lighting) and the DC motor (simulating a fan). A manual switch is the only way to turn the system back on.

## How it works

1. **Switch ON:** the system turns on the LEDs and the motor and starts a 10-second countdown.
2. **Motion detected:** the countdown resets to 10.
3. **No motion:** the countdown goes down one second at a time.
4. **Countdown reaches 00:00:** everything turns off and the LCD shows the `>|<` logo.
5. **To restart:** turn the switch off and on again.

The switch uses edge detection (it reacts to the moment it goes from OFF to ON), so the system never re-activates by itself while the switch stays on.
 
## Hardware

| Component | Purpose |
|---|---|
| ESP32 DevKit (Wroom) | Main controller |
| PIR sensor HC-SR501 | Presence detection |
| LCD 2004A (20x4) with I2C module (address `0x27`) | Status display |
| L298N motor driver | Controls the motor |
| Yellow DC gear motor | Simulates the classroom fan |
| 3 LEDs + 220 Ω resistors | Simulate classroom lighting |
| ON/OFF switch | Manual activation |
| External battery pack (6 V) | Powers the motor through the L298N |

## Pin connections

| Component | Pin | ESP32 |
|---|---|---|
| PIR sensor | OUT | GPIO26 |
| PIR sensor | VCC / GND | 5V / GND |
| Switch | Signal | GPIO18 |
| Switch | Other terminal | 3.3V |
| L298N | ENA | GPIO13 |
| L298N | IN1 | GPIO19 |
| L298N | IN2 | GPIO23 |
| L298N | GND | GND (shared with ESP32) |
| LED 1 | Anode (through 220 Ω) | GPIO25 |
| LED 2 | Anode (through 220 Ω) | GPIO33 |
| LED 3 | Anode (through 220 Ω) | GPIO32 |
| LCD I2C | SDA | GPIO21 |
| LCD I2C | SCL | GPIO22 |
| LCD I2C | VCC / GND | 5V / GND |

**Important notes**
- ESP32 GPIO pins are **not 5V tolerant**. The switch must go to 3.3V, never 5V.
- The motor is powered by the external battery pack, not by the ESP32. All grounds must be connected together.
- GPIO34, 35, 36 and 39 are input-only and cannot drive outputs.

## Software setup

1. Install the [Arduino IDE](https://www.arduino.cc/en/software).
2. Add ESP32 board support (Boards Manager → search `esp32` by Espressif).
3. Install the library **LiquidCrystal I2C** by Frank de Brabander (Library Manager).
4. Open `src/sistema_aulas/sistema_aulas.ino`.
5. Select board **ESP32 Dev Module** and the correct COM port.
6. Upload. Serial Monitor runs at **115200 baud**.

If the LCD stays blank, run an I2C scanner to confirm the address. This project uses `0x27`; some modules use `0x3F`.

## Team

- Sebastian Garcia Aguilera
- Maria Victoria Marquez Santistevan
- Sergio Andres Molina Oblitas

**Advisor:** Ing. Valeria Gutierrez Yañez
Course: TR 110 Fundamentos de TI, Faculty of Engineering, UPSA, 2026

## License

Released under the MIT License. See [LICENSE](LICENSE).
