# E-Ink Family Messenger - Firmware Guide

Complete guide for setting up and uploading the ESP32 firmware for your E-Ink Family Messenger device.

## Table of Contents

- [Prerequisites](#prerequisites)
- [Arduino IDE Setup](#arduino-ide-setup)
- [ESP32 Board Support](#esp32-board-support)
- [Required Libraries](#required-libraries)
- [Configuration](#configuration)
- [Upload Process](#upload-process)
- [Testing](#testing)
- [Troubleshooting](#troubleshooting)

---

## Prerequisites

### Hardware Required
- ESP32 development board (ESP32-DevKitC, NodeMCU-32S, or similar)
- Waveshare 2.9" e-ink display (black/white)
- 5 push buttons (momentary, normally open)
- USB cable (for programming)
- Computer with USB port

### Software Required
- Arduino IDE 1.8.19 or later (or Arduino IDE 2.x)
- USB drivers for your ESP32 board

---

## Arduino IDE Setup

### Download and Install

1. **Download Arduino IDE**
   - Visit: https://www.arduino.cc/en/software
   - Download for your operating system (Windows, Mac, Linux)
   - Install following the standard process

2. **Install USB Drivers** (if needed)
   - **Windows**: Install CP210x or CH340 drivers depending on your ESP32 board
     - CP210x: https://www.silabs.com/developers/usb-to-uart-bridge-vcp-drivers
     - CH340: http://www.wch-ic.com/downloads/CH341SER_ZIP.html
   - **Mac/Linux**: Usually work out of the box

3. **Launch Arduino IDE**
   - Open the application
   - Go to File → Preferences

---

## ESP32 Board Support

### Add ESP32 Board Manager URL

1. **Open Preferences**
   - Arduino IDE 1.x: File → Preferences
   - Arduino IDE 2.x: File → Preferences

2. **Add Board Manager URL**
   - Find "Additional Board Manager URLs"
   - Add: `https://raw.githubusercontent.com/espressif/arduino-esp32/gh-pages/package_esp32_index.json`
   - Click OK

3. **Install ESP32 Platform**
   - Go to Tools → Board → Boards Manager
   - Search for "esp32"
   - Install "esp32 by Espressif Systems" (version 2.0.0 or later)
   - Wait for installation to complete (may take several minutes)

4. **Select Your Board**
   - Go to Tools → Board → ESP32 Arduino
   - Select your specific board model (e.g., "ESP32 Dev Module")

---

## Required Libraries

Install the following libraries through the Arduino Library Manager:

### Installation Steps

1. Open Tools → Manage Libraries (or Sketch → Include Library → Manage Libraries)
2. Search and install each library:

### Library List

| Library Name | Version | Purpose |
|--------------|---------|---------|
| **GxEPD2** | 1.5.0+ | E-ink display driver |
| **Adafruit GFX Library** | 1.11.0+ | Graphics support |
| **ArduinoJson** | 6.21.0+ | JSON parsing |

### Detailed Installation

#### 1. GxEPD2 (E-Ink Display Driver)
```
Tools → Manage Libraries
Search: "GxEPD2"
Install: "GxEPD2 by Jean-Marc Zingg"
```

#### 2. Adafruit GFX (Graphics Library)
```
Tools → Manage Libraries
Search: "Adafruit GFX"
Install: "Adafruit GFX Library by Adafruit"
```

#### 3. ArduinoJson (JSON Handling)
```
Tools → Manage Libraries
Search: "ArduinoJson"
Install: "ArduinoJson by Benoit Blanchon"
```

### Built-in Libraries (Already Included)
- WiFi
- HTTPClient
- SPI

---

## Configuration

### Step 1: Copy Configuration File

1. Navigate to the firmware folder
2. Make a copy of `config_example.h`
3. Rename it to `config.h`

```bash
# Linux/Mac
cp config_example.h config.h

# Windows (Command Prompt)
copy config_example.h config.h
```

### Step 2: Edit Configuration

Open `config.h` and update the following:

#### WiFi Settings
```cpp
#define WIFI_SSID "YourWiFiName"
#define WIFI_PASSWORD "YourWiFiPassword"
```

#### Server Settings
```cpp
// For local testing
#define SERVER_URL "http://192.168.1.100:3000"

// For Raspberry Pi
#define SERVER_URL "http://raspberrypi.local:3000"

// For cloud server
#define SERVER_URL "https://your-domain.com"
```

#### Device Settings
```cpp
#define DEVICE_ID "living-room-device"
#define DEVICE_NAME "Living Room Messenger"
```

#### Button Messages (Optional)
Customize what each button sends:
```cpp
#define BUTTON1_MESSAGE "I love you! ❤️"
#define BUTTON1_EMOJI "❤️"
```

### Step 3: Verify Pin Configuration

Check that the pin definitions match your wiring:

```cpp
// Display pins (in main .ino file)
CS:   GPIO 5
DC:   GPIO 17
RST:  GPIO 16
BUSY: GPIO 4

// Button pins (in config.h)
#define BUTTON1_PIN 32
#define BUTTON2_PIN 33
#define BUTTON3_PIN 25
#define BUTTON4_PIN 26
#define BUTTON5_PIN 27
```

---

## Upload Process

### Step 1: Open Firmware

1. Launch Arduino IDE
2. Open `eink_messenger.ino`
3. Verify `config.h` is in the same folder

### Step 2: Configure Board Settings

Go to Tools menu and configure:

```
Board: "ESP32 Dev Module"
Upload Speed: 115200
CPU Frequency: 240MHz
Flash Frequency: 80MHz
Flash Mode: QIO
Flash Size: 4MB (32Mb)
Partition Scheme: Default 4MB with spiffs
Core Debug Level: None
Port: [Select your ESP32's COM port]
```

**Port Selection:**
- Windows: Usually COM3, COM4, etc.
- Mac: /dev/cu.usbserial-XXXX
- Linux: /dev/ttyUSB0 or /dev/ttyACM0

### Step 3: Compile (Verify)

1. Click the checkmark (✓) or Sketch → Verify/Compile
2. Wait for compilation to finish
3. Check for errors in the output window
4. Fix any errors before proceeding

### Step 4: Upload

1. Connect ESP32 to computer via USB
2. Press and hold the BOOT button on ESP32 (if needed)
3. Click the arrow (→) or Sketch → Upload
4. Wait for upload to complete
5. Release BOOT button once uploading starts

**Progress indicators:**
```
Connecting........___....
Writing at 0x00010000... (10%)
...
Leaving... Hard resetting via RTS pin...
```

### Step 5: Monitor Serial Output

1. Open Tools → Serial Monitor
2. Set baud rate to: 115200
3. Watch for startup messages:

```
=== E-Ink Family Messenger ===
Firmware Version: 1.0.0
Initializing e-ink display...
Display initialized
Initializing buttons...
Button 1 on pin 32: 'I love you! ❤️'
Button 2 on pin 33: 'Thinking of you'
...
Connecting to WiFi: YourNetwork
WiFi connected!
IP address: 192.168.1.150
Device registered successfully
Setup complete. Device ready.
```

---

## Testing

### Basic Tests

#### 1. Display Test
- Device should show "E-Ink Messenger" on startup
- Display should update with "Ready! Press any button"

#### 2. WiFi Test
- Serial monitor should show WiFi connection
- IP address should be displayed
- Check that IP is on correct network

#### 3. Button Test
- Press each button one at a time
- Display should show "Sending..." then "Sent!"
- Serial monitor should confirm message sending

#### 4. Server Communication Test
- Press a button
- Check server logs for received message
- Verify message appears in web interface

### Advanced Tests

#### 5. Message Reception Test
- Send a test message from web interface
- Device should receive and display it within 5 seconds
- Message should show emoji and text

#### 6. WiFi Reconnection Test
- Disable WiFi router briefly
- Re-enable WiFi
- Device should reconnect automatically within 30 seconds

#### 7. Multi-Device Test
- Set up two devices with different DEVICE_IDs
- Pair them using web interface
- Send messages between devices

---

## Troubleshooting

### Upload Issues

#### "Failed to connect to ESP32"
**Solution:**
- Hold BOOT button during upload
- Check USB cable (try a different one)
- Verify correct COM port selected
- Try reducing Upload Speed to 115200

#### "Port is not available"
**Solution:**
- Close Serial Monitor
- Disconnect other serial programs
- Restart Arduino IDE
- Try a different USB port

#### "Sketch too big"
**Solution:**
- Change Partition Scheme to "No OTA (2MB APP/2MB SPIFFS)"
- Or use "Minimal SPIFFS (1.9MB APP with OTA)"

### Display Issues

#### Display shows nothing
**Checklist:**
1. Verify display has power (check voltage: 3.3V)
2. Check SPI connections (CLK, DIN, CS, DC, RST, BUSY)
3. Verify display model matches code
4. Try the GxEPD2 example sketch first
5. Measure BUSY pin - should go HIGH then LOW during update

#### Display shows garbage or partial image
**Solution:**
- Check wire connections (loose wires?)
- Verify SPI frequency isn't too high
- Try adding delay after initialization
- Check power supply current capacity (need 100-300mA during refresh)

#### Display doesn't refresh
**Solution:**
- Verify BUSY pin connection
- Check if display is in hibernate mode
- Press reset button on ESP32
- Re-upload firmware

### WiFi Issues

#### Cannot connect to WiFi
**Checklist:**
1. Verify SSID and password are correct (case-sensitive!)
2. Check WiFi is 2.4GHz (ESP32 doesn't support 5GHz)
3. Move ESP32 closer to router
4. Check router isn't blocking new devices
5. Try a mobile hotspot for testing

#### WiFi connects then disconnects
**Solution:**
- Check power supply (need stable 500mA+)
- Reduce WiFi transmit power: `WiFi.setTxPower(WIFI_POWER_11dBm);`
- Check for interference from other devices
- Update WiFi router firmware

### Button Issues

#### Button presses not detected
**Checklist:**
1. Verify button wiring (GPIO to GND when pressed)
2. Check pull-up resistors are enabled (INPUT_PULLUP)
3. Test button with multimeter
4. Verify GPIO pins aren't used by other functions
5. Check for proper debounce delay

#### Button triggers multiple times
**Solution:**
- Increase DEBOUNCE_DELAY (try 100ms)
- Check button quality (cheap buttons bounce more)
- Add hardware debounce (0.1µF capacitor across button)

#### Wrong button detected
**Solution:**
- Verify pin numbers in config.h match wiring
- Check for short circuits
- Test one button at a time

### Server Communication Issues

#### "Registration failed"
**Checklist:**
1. Verify SERVER_URL is correct (no trailing slash)
2. Check server is running and accessible
3. Ping server from computer: `ping 192.168.1.100`
4. Verify firewall isn't blocking port 3000
5. Check server logs for errors

#### Messages not sending
**Solution:**
- Check WiFi is connected (status bar shows "W")
- Verify DEVICE_ID is registered on server
- Check Serial Monitor for HTTP error codes
- Test server API directly with curl/Postman

#### Messages not receiving
**Solution:**
- Verify device pairing on server
- Check MESSAGE_CHECK_INTERVAL (default 5s)
- Confirm messages exist on server (check web UI)
- Look for JSON parsing errors in Serial Monitor

### Memory Issues

#### "Guru Meditation Error" or random crashes
**Solution:**
- Reduce MAX_MESSAGES in config
- Check for memory leaks
- Add more delays in loop()
- Monitor stack usage in Serial output
- Disable debug logging

#### "Out of memory" during compile
**Solution:**
- Update to latest ESP32 board package
- Use ArduinoJson v6 (not v5)
- Reduce JSON document sizes
- Close other programs while compiling

### Common Error Messages

| Error | Cause | Solution |
|-------|-------|----------|
| `WiFi.status() = 6` | WiFi disconnected | Check credentials, signal strength |
| `HTTP code: -1` | Timeout | Check server URL, network |
| `HTTP code: 404` | Wrong endpoint | Verify server is running |
| `HTTP code: 500` | Server error | Check server logs |
| `JSON parsing failed` | Malformed response | Check server JSON format |

---

## Serial Monitor Commands

Add these debug commands to help troubleshooting (optional enhancement):

```cpp
// In loop(), add:
if (Serial.available()) {
  char cmd = Serial.read();
  switch(cmd) {
    case 's': printStatus(); break;
    case 'w': connectWiFi(); break;
    case 'r': registerDevice(); break;
    case 't': sendMessage("Test", "🧪"); break;
  }
}
```

Commands:
- `s` - Print status
- `w` - Reconnect WiFi
- `r` - Re-register device
- `t` - Send test message

---

## Performance Optimization

### Battery Life Optimization
```cpp
// Increase check intervals
#define MESSAGE_CHECK_INTERVAL 30000  // 30 seconds instead of 5

// Enable deep sleep (advanced)
esp_sleep_enable_timer_wakeup(60 * 1000000); // 60 seconds
esp_deep_sleep_start();
```

### Display Speed Optimization
```cpp
// Use partial refresh (requires compatible display)
display.setPartialWindow(0, 0, width, height);

// Reduce refresh quality for speed
display.setRotation(1);  // Ensure correct rotation
```

---

## Advanced Configuration

### Custom Display Models

If using a different e-ink display:

```cpp
// 1.54" display
GxEPD2_BW<GxEPD2_154, GxEPD2_154::HEIGHT> display(...);

// 4.2" display  
GxEPD2_BW<GxEPD2_420, GxEPD2_420::HEIGHT> display(...);

// 7.5" display
GxEPD2_BW<GxEPD2_750, GxEPD2_750::HEIGHT> display(...);
```

### Different Button Counts

For fewer buttons:
```cpp
#define NUM_BUTTONS 3
// Remove unused button definitions
```

For more buttons:
```cpp
#define NUM_BUTTONS 8
// Add more button definitions and pins
```

---

## Firmware Updates

### Over-The-Air (OTA) Updates

To enable OTA updates for future firmware uploads:

```cpp
#include <ArduinoOTA.h>

// In setup():
ArduinoOTA.setHostname(DEVICE_ID);
ArduinoOTA.begin();

// In loop():
ArduinoOTA.handle();
```

Then upload via Network port instead of USB.

---

## Getting Help

### Information to Provide

When asking for help, include:

1. **Hardware details:**
   - ESP32 board model
   - Display model and size
   - Power supply specifications

2. **Software versions:**
   - Arduino IDE version
   - ESP32 board package version
   - Library versions

3. **Complete Serial Monitor output**

4. **Configuration (remove passwords!):**
   ```cpp
   WIFI_SSID: "MyNetwork"
   SERVER_URL: "http://192.168.1.100:3000"
   DEVICE_ID: "device1"
   ```

5. **Exact error messages**

### Support Resources

- **GitHub Issues**: Post detailed bug reports
- **Arduino Forum**: Community support
- **ESP32 Forum**: Hardware-specific questions
- **GxEPD2 Examples**: Test display functionality

---

## Next Steps

After successfully uploading firmware:

1. ✅ Verify device appears on server dashboard
2. ✅ Test all 5 buttons
3. ✅ Pair with another device
4. ✅ Send test messages from web interface
5. ✅ Customize button messages for your family
6. ✅ Build an enclosure (see ASSEMBLY.md)

**Congratulations!** Your E-Ink Family Messenger firmware is ready! 🎉

Proceed to the USAGE.md guide for daily operation tips.
