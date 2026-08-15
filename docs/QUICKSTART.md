# E-Ink Family Messenger - Quick Start Guide

Get your E-Ink Family Messenger up and running in 5 easy steps!

## Overview

This guide will take you from zero to a fully working family messenger system. Total time: 2-4 hours for your first device.

---

## Step 1: Order Parts (15 minutes)

### Essential Components

| Component | Quantity | Est. Cost | Where to Buy |
|-----------|----------|-----------|--------------|
| ESP32 Development Board | 1 | $6-10 | Amazon, AliExpress |
| Waveshare 2.9" E-Ink Display | 1 | $15-25 | Amazon, Waveshare store |
| Push Buttons (momentary) | 5 | $3-5 | Amazon, local electronics |
| Jumper Wires (F-F) | 15 | $3-5 | Amazon, local electronics |
| Micro USB Cable | 1 | $3-5 | Amazon (or use existing) |
| Breadboard | 1 | $3-5 | Amazon, local electronics |

**Total Cost per Device:** $33-55 USD

### Optional Components

- 3.7V LiPo battery + charger ($10-15) - for wireless operation
- Project enclosure ($5-15) - for a finished look
- USB power adapter ($5-10) - if you don't have one

### Recommended Starter Kit

**For 2 Devices (Mom + Dad):**
- 2x ESP32 boards
- 2x E-ink displays
- 10x buttons
- 1x jumper wire kit
- 2x USB cables
- 2x breadboards

**Total: $65-110 USD**

### Shopping Tips

1. **AliExpress:** Cheapest but slowest shipping (2-4 weeks)
2. **Amazon:** Faster shipping (1-3 days) but more expensive
3. **Local Electronics Store:** Immediate but most expensive

See [SHOPPING.md](SHOPPING.md) for detailed supplier links and bulk ordering tips.

---

## Step 2: Setup Software (30 minutes)

### A. Install Arduino IDE

1. Download Arduino IDE from https://www.arduino.cc/en/software
2. Install for your operating system (Windows/Mac/Linux)
3. Launch Arduino IDE

### B. Add ESP32 Support

1. Open Arduino IDE
2. Go to **File → Preferences**
3. In "Additional Board Manager URLs", add:
   ```
   https://raw.githubusercontent.com/espressif/arduino-esp32/gh-pages/package_esp32_index.json
   ```
4. Go to **Tools → Board → Boards Manager**
5. Search for "esp32"
6. Install "esp32 by Espressif Systems"

### C. Install Required Libraries

1. Go to **Tools → Manage Libraries**
2. Install these libraries:
   - **GxEPD2** (by Jean-Marc Zingg)
   - **Adafruit GFX Library** (by Adafruit)
   - **ArduinoJson** (by Benoit Blanchon)

### D. Setup Backend Server

1. Install Node.js from https://nodejs.org/ (LTS version)
2. Open terminal/command prompt
3. Navigate to the backend folder:
   ```bash
   cd eink-family-messenger/backend
   ```
4. Install dependencies:
   ```bash
   npm install
   ```
5. Start the server:
   ```bash
   node server.js
   ```
6. Open browser to http://localhost:3000 - you should see the control panel

**Keep the server running in this terminal window!**

---

## Step 3: Assemble Hardware (45 minutes)

### Display Connection

Connect e-ink display to ESP32:

| Display Pin | ESP32 Pin |
|-------------|-----------|
| VCC | 3.3V |
| GND | GND |
| DIN (MOSI) | GPIO 23 |
| CLK (SCK) | GPIO 18 |
| CS | GPIO 5 |
| DC | GPIO 17 |
| RST | GPIO 16 |
| BUSY | GPIO 4 |

### Button Connections

Connect 5 buttons to ESP32:

| Button # | ESP32 GPIO | Other Pin |
|----------|------------|-----------|
| Button 1 | GPIO 32 | GND |
| Button 2 | GPIO 33 | GND |
| Button 3 | GPIO 25 | GND |
| Button 4 | GPIO 26 | GND |
| Button 5 | GPIO 27 | GND |

**Note:** One side of each button connects to GPIO, other side to GND. The firmware uses internal pull-up resistors.

### Visual Guide

```
ESP32                          E-Ink Display
┌─────────┐                    ┌──────────┐
│  3.3V   ├────────────────────┤ VCC      │
│  GND    ├────────────────────┤ GND      │
│  GPIO23 ├────────────────────┤ DIN      │
│  GPIO18 ├────────────────────┤ CLK      │
│  GPIO5  ├────────────────────┤ CS       │
│  GPIO17 ├────────────────────┤ DC       │
│  GPIO16 ├────────────────────┤ RST      │
│  GPIO4  ├────────────────────┤ BUSY     │
└─────────┘                    └──────────┘

ESP32                          Buttons
┌─────────┐                    
│  GPIO32 ├────[BTN1]────GND
│  GPIO33 ├────[BTN2]────GND
│  GPIO25 ├────[BTN3]────GND
│  GPIO26 ├────[BTN4]────GND
│  GPIO27 ├────[BTN5]────GND
└─────────┘
```

### Testing Tips

1. **Double-check connections** - Most issues come from loose wires
2. **Test display first** - Connect display, run GxEPD2 example sketch
3. **Test buttons** - Use a simple button test sketch before full firmware
4. **Use a breadboard** - Makes testing and debugging easier

See [ASSEMBLY.md](ASSEMBLY.md) for detailed photos and wiring diagrams.

---

## Step 4: Configure & Upload (30 minutes)

### A. Configure WiFi and Server

1. Open `firmware/config_example.h`
2. Save it as `config.h`
3. Edit these settings:

```cpp
// Your WiFi credentials
#define WIFI_SSID "YourWiFiName"
#define WIFI_PASSWORD "YourWiFiPassword"

// Server URL (use your computer's IP address)
// Find it: Windows (ipconfig), Mac/Linux (ifconfig)
#define SERVER_URL "http://192.168.1.100:3000"

// Unique device ID
#define DEVICE_ID "mom-device"
#define DEVICE_NAME "Mom's Messenger"
```

**Finding Your IP Address:**

- **Windows:** Open Command Prompt, type `ipconfig`, look for "IPv4 Address"
- **Mac:** System Preferences → Network → Look for "IP Address"
- **Linux:** Terminal, type `hostname -I`

### B. Customize Button Messages (Optional)

Edit in `config.h`:

```cpp
#define BUTTON1_MESSAGE "I love you! ❤️"
#define BUTTON1_EMOJI "❤️"

#define BUTTON2_MESSAGE "Miss you!"
#define BUTTON2_EMOJI "💭"

// ... customize all 5 buttons
```

### C. Upload Firmware

1. Connect ESP32 to computer via USB
2. Open `eink_messenger.ino` in Arduino IDE
3. Select your board: **Tools → Board → ESP32 Dev Module**
4. Select your port: **Tools → Port → (your ESP32's COM port)**
5. Click **Upload** (arrow button)
6. Wait for "Done uploading"

### D. Monitor Serial Output

1. Open **Tools → Serial Monitor**
2. Set baud rate to **115200**
3. You should see:

```
=== E-Ink Family Messenger ===
Firmware Version: 1.0.0
Initializing e-ink display...
Display initialized
Connecting to WiFi: YourNetwork
WiFi connected!
IP address: 192.168.1.150
Device registered successfully
Setup complete. Device ready.
```

**If you see errors, check [firmware/README.md](../firmware/README.md) troubleshooting section.**

---

## Step 5: Test & Use (15 minutes)

### A. Verify Device Registration

1. Open browser to http://localhost:3000
2. Click "Devices" tab
3. You should see your device listed as "Online"

### B. Setup Second Device (if available)

1. Repeat Steps 3-4 with a different `DEVICE_ID` (e.g., "dad-device")
2. Verify second device appears in web interface

### C. Pair Devices

1. In web interface, click "Pair Devices" tab
2. Select "mom-device" and "dad-device"
3. Click "Create Pairing"
4. Verify pairing appears in the list

### D. Send Your First Message!

**Method 1: Using Physical Button**
1. Press Button 1 on first device
2. Display should show "Sending..." then "Sent!"
3. Second device should receive and display the message within 5 seconds

**Method 2: Using Web Interface**
1. Click "Send Message" tab
2. Select sending device
3. Enter message and emoji
4. Click "Send Message"
5. Physical device should receive it

### E. Celebrate! 🎉

Congratulations! Your E-Ink Family Messenger is working!

---

## What's Next?

### For Daily Use

- Place devices in convenient locations
- Teach family members which buttons do what
- Send messages throughout the day

### Enhance Your Device

- Build a nice enclosure (see [ASSEMBLY.md](ASSEMBLY.md))
- Add battery power for wireless operation
- Customize button messages for your family
- Set up server to auto-start on boot

### Add More Devices

- Create messengers for kids, grandparents, etc.
- Each additional device costs $33-55
- Can pair multiple devices together

### Troubleshooting

If something isn't working:

1. Check Serial Monitor for error messages
2. Verify all wire connections
3. Confirm WiFi credentials are correct
4. Make sure server is running
5. Check [USAGE.md](USAGE.md) troubleshooting section

---

## Quick Reference Card

Print this and keep it handy:

### Button Functions (Default)
```
┌─────────────────────────────┐
│  Button 1:  I love you! ❤️   │
│  Button 2:  Thinking of you  │
│  Button 3:  On my way home   │
│  Button 4:  Call me          │
│  Button 5:  Good night!      │
└─────────────────────────────┘
```

### Status Indicators
- **W** in corner = WiFi connected
- **S** in corner = Server connected
- **Numbers** = Messages sent/received

### Server Access
- Local: http://localhost:3000
- Network: http://YOUR_IP:3000

### Restart Device
- Unplug USB and plug back in
- Or press RESET button on ESP32

---

## Common First-Time Issues

### "WiFi connection failed"
- ✅ Double-check SSID and password (case-sensitive!)
- ✅ Make sure WiFi is 2.4GHz (ESP32 doesn't support 5GHz)
- ✅ Move ESP32 closer to router

### "Server registration failed"
- ✅ Verify server is running (check terminal)
- ✅ Confirm SERVER_URL uses correct IP address
- ✅ Try accessing server URL in browser
- ✅ Check firewall isn't blocking port 3000

### "Display shows nothing"
- ✅ Verify all display connections
- ✅ Check display has power (3.3V, not 5V!)
- ✅ Try the GxEPD2 example sketches first

### "Buttons don't work"
- ✅ Check button wiring (GPIO to GND)
- ✅ Verify GPIO pin numbers in config
- ✅ Test buttons with multimeter

### "Messages not routing"
- ✅ Confirm devices are paired in web interface
- ✅ Check both devices are online
- ✅ Verify DEVICE_ID is unique for each device

---

## Success Checklist

Before you're done, verify:

- ✅ Server running and accessible
- ✅ Device shows "WiFi Connected" on display
- ✅ Device appears as "Online" in web interface
- ✅ Can send message from web interface to device
- ✅ Can press physical button to send message
- ✅ Messages appear on paired device within 5 seconds
- ✅ All 5 buttons work correctly

---

## Getting Help

### Documentation
- [Hardware Guide](HARDWARE.md) - Detailed component info
- [Assembly Guide](ASSEMBLY.md) - Step-by-step building
- [Usage Guide](USAGE.md) - Daily operation and tips
- [Firmware README](../firmware/README.md) - Code and troubleshooting
- [Backend README](../backend/README.md) - Server setup

### Online Support
- GitHub Issues: Post detailed questions
- Arduino Forum: Community help
- r/esp32: Reddit community

### Share Your Build!
- Post photos of your finished messenger
- Share custom button messages
- Help others troubleshoot

---

## Time Investment Summary

| Phase | Time | Can Skip? |
|-------|------|-----------|
| Ordering parts | 15 min | No |
| Waiting for delivery | 1-14 days | No |
| Software setup | 30 min | No |
| Assembly | 45 min | No |
| Configuration | 30 min | No |
| Testing | 15 min | No |
| **Total active time** | **2h 15min** | - |
| Enclosure (optional) | 1-2 hours | Yes |
| Battery setup (optional) | 30 min | Yes |

---

## Next Steps

You're ready to go! Here's what to do next:

1. **Start Using It Daily**
   - Place in convenient locations
   - Send messages throughout the day
   - Get family members comfortable with it

2. **Expand Your Network**
   - Build second and third devices
   - Connect extended family
   - Create device for elderly parents

3. **Customize**
   - Design/3D print an enclosure
   - Add battery power
   - Customize messages for your family

4. **Deploy Server Permanently**
   - Set up Raspberry Pi as dedicated server
   - Or deploy to cloud for remote access
   - Enable auto-start on boot

**Happy Messaging! 💬❤️**

---

*Need help? Check [USAGE.md](USAGE.md) for troubleshooting and daily operation tips.*
