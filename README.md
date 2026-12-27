# ESP-Pipboy
A basic Pipboy implementation for the Guition **JC3248W535**.

Built on top of Northman54's excellent 'JC3248W535 ESP-IDF + LVGL base project'.

Key features:
- Proper functional implementation, not static screenshots
- User settable character attributes. Loaded at runtime from the SD card.

Upcoming features:
- Reconfiguration via WiFi
- Background Music
- Scan lines

# Parts List
## Minimum
- JC3248W535 ESP32-S3 Dev Board
    - https://www.aliexpress.com/item/1005008555464310.html
    - https://www.aliexpress.com/item/1005007641039070.html
- USB-C Cable. Any cable should be fine as long as it supports data transmission.

## Added Features
- SD Card
    - For loading custom attributes
- Battery for portability.
    - PL103665 3000mah battery gives ~18 hours of battery life (at last test). Definitely less if music is playing
    - The header is a 2pin JST 1.25
    - https://www.aliexpress.com/item/1005012786193164.html
- 1-Pole 5-Position Rotary Switch
    - You can alternatively use a 10 or 12 Position Rotary Switch if they are more available in your country, you'll just need to adjust the stop washer yourself
- EC11 Rotary Encoder 
- Speaker for music
    - The header is a 2pin JST 1.25

# Easy Mode install
Install using the Web flasher.
1. Browse to https://ericgoldsteinnz.github.io/esp-pipboy/
2. Plug the JC3248W535 into your computer via USB-C
3. Click "Connect & Flash"
4. Select the device you want to flash. If you are unsure then plug and unplug the device to see which one disappears from the list.
5. Click "Connect". Click "Install esp-pipboy Firmware". Click "Install".
7. Wait for the firmware to install.
8. The pipboy screen should flash on when its finished. Congratulations you're done! You can now unplug the usb cable.

# Custom Attributes
- Extract the SD card and put it into your computer. You may need a USB-SDcard adapter for this.
- If it's not already there, place a copy of the config.json file from the *Reference* folder into the root of the SD card. It cannot be inside any folders.
- Edit this json file using notepad/text editor/etc

## Common Errors
### Linux: Permissions to Access

### ALL: "Failed to open serial port"
The serial port is most likely already in use by another application. Check that you don't have Serial Monitor, PlatformIO, ArduinoIDE, or another browser tab with the flsaher already open. 


# Build from Source
1. Install VS Code
2. Install the PlatformIO extension inside VS Code
3. In the bottom-left click the 'PlatformIO: Upload' arrow.

## Dependencies
- PlatformIO + ESP-IDF 5.2 (`espressif32@6.6.0`)
- LVGL 8.4.0 (pulled automatically via `lib_deps`)

## Project layout

| Path | What it is |
| --- | --- |
| `src/main.c` | `app_main()`: starts the display, sets rotation and screen-off timeout, calls `ui_init()` |
| `src/ui/` | Main UI builder |

## Pins

Used by this project:

| Function | GPIO |
| --- | --- |
| LCD QSPI CS / CLK | 45 / 47 |
| LCD QSPI D0–D3 | 21, 48, 40, 39 |
| LCD TE (tearing) | 38 |
| Backlight (PWM) | 1 |
| Touch I2C SDA / SCL | 4 / 8 |

On the board but not initialized here:

| Function | GPIO |
| --- | --- |
| microSD (SPI) CS / CLK / MOSI / MISO | 10 / 12 / 11 / 13 |
| Speaker amp (I2S) LRCLK / BCLK / DATA | 2 / 42 / 41 |
| Battery voltage (ADC) | 5 |
| Header P2 | 5, 6, 7, 15, 16, 46, 9, 14 |
| Headers P3 / P4 | 17, 18 |


## Credits

Based on the manufacturer's DEMO_LVGL package and the PlatformIO port by NorthernMan54.
