Hat-Mochi — Wiring Guide

Hardware Connection

Hat-Mochi uses the ESP32-C3 Super Mini microcontroller and an SSD1306 OLED display.

Components

- ESP32-C3 Super Mini
- SSD1306 OLED Display (128×64)
- Jumper wires

Pin Configuration

OLED Display| ESP32-C3 Super Mini
VCC| 3.3V
GND| GND
SDA| GPIO 8
SCL| GPIO 9

Display Configuration

- Display controller: SSD1306
- Resolution: 128×64
- Communication interface: I2C
- I2C address: 0x3C

Notes

- Check all pin connections before powering the board.
- Use 3.3V power for the display.
- The firmware uses GPIO 8 for SDA and GPIO 9 for SCL.
- I2C is initialized using "Wire.begin(8, 9)".

---

Project: Hat-Mochi
Platform: ESP32-C3 Super Mini
Display: SSD1306 OLED 128×64
Documentation Version: 1.0.0
