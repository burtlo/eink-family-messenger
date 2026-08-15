# E-Ink Family Messenger - Build Checklist

Complete phase-by-phase checklist to track your progress from planning to deployment.

---

## How to Use This Checklist

- ✅ Check off items as you complete them
- ⏱️ Track your time in each phase
- 📝 Make notes about issues or modifications
- 🎯 Use this to estimate additional builds

**Tip:** Print this checklist or copy to a task manager!

---

## Phase 0: Planning & Preparation

**Estimated Time:** 30-60 minutes

### Research & Decision Making
- [ ] Read QUICKSTART.md overview
- [ ] Review HARDWARE.md for component options
- [ ] Decide on single device or multi-device system
- [ ] Choose display size (recommend 2.9")
- [ ] Decide on power method (USB or battery)
- [ ] Plan budget ($33-79 per device)
- [ ] Identify family members who will use it

### Shopping Planning
- [ ] Review SHOPPING.md for supplier options
- [ ] Compare Amazon vs AliExpress pricing
- [ ] Decide on shipping speed vs cost
- [ ] Check for existing components you can reuse
- [ ] Create shopping cart(s)
- [ ] Calculate total cost

**Time Spent:** _____ minutes
**Total Budget:** $_____.00
**Notes:**
```





```

---

## Phase 1: Ordering Parts

**Estimated Time:** 15-30 minutes

### Essential Components (Per Device)
- [ ] ESP32 Development Board (quantity: ____)
- [ ] Waveshare 2.9" E-Ink Display (quantity: ____)
- [ ] Push Buttons 12x12mm (at least 5 per device)
- [ ] Jumper Wires Female-to-Female (at least 15 per device)
- [ ] Micro USB Cable (quantity: ____)
- [ ] Breadboard 400+ points (quantity: ____)

### Optional Components
- [ ] USB Power Adapter(s)
- [ ] Project Enclosure(s)
- [ ] LiPo Battery + Charger (if battery-powered)
- [ ] Perfboard (if permanent build)
- [ ] Standoffs for display mounting
- [ ] Heat shrink tubing

### Tools (If Needed)
- [ ] Multimeter
- [ ] Wire strippers
- [ ] Soldering iron & solder (for permanent build)
- [ ] Small screwdrivers
- [ ] Flush cutters

### Order Tracking
- [ ] Orders placed
- [ ] Order confirmation(s) received
- [ ] Estimated delivery date: ____________
- [ ] Tracking numbers: ____________________

**Time Spent:** _____ minutes
**Waiting Period:** _____ days
**Notes:**
```





```

---

## Phase 2: Software Setup

**Estimated Time:** 30-45 minutes

### Arduino IDE Setup
- [ ] Download Arduino IDE from arduino.cc
- [ ] Install Arduino IDE
- [ ] Launch and verify it opens
- [ ] Add ESP32 board manager URL to preferences
- [ ] Install ESP32 board support via Boards Manager
- [ ] Select "ESP32 Dev Module" from boards menu

### Library Installation
- [ ] Open Library Manager (Tools → Manage Libraries)
- [ ] Install: GxEPD2 by Jean-Marc Zingg
- [ ] Install: Adafruit GFX Library
- [ ] Install: ArduinoJson by Benoit Blanchon
- [ ] Verify all libraries installed successfully

### USB Driver Setup
- [ ] Determine which USB chip your ESP32 uses (CP2102 or CH340)
- [ ] Download appropriate driver (if needed)
- [ ] Install driver
- [ ] Test: Connect ESP32 and check Device Manager/System Info

### Backend Server Setup
- [ ] Download and install Node.js (LTS version)
- [ ] Verify installation: `node --version`
- [ ] Navigate to backend folder
- [ ] Run: `npm install`
- [ ] Verify dependencies installed
- [ ] Test server: `node server.js`
- [ ] Access web interface: http://localhost:3000
- [ ] Stop server (Ctrl+C) - will start again later

**Time Spent:** _____ minutes
**Node.js Version:** ____________
**Issues Encountered:**
```





```

---

## Phase 3: Hardware Assembly

**Estimated Time:** 45-90 minutes (first device)

### Pre-Assembly Checks
- [ ] All parts arrived
- [ ] Verify no damaged components
- [ ] Clear workspace prepared
- [ ] Good lighting
- [ ] Tools gathered

### Component Testing
- [ ] Test ESP32: Connect via USB, power LED lights
- [ ] Test display: Visual inspection, no damage
- [ ] Test buttons: Multimeter continuity test
- [ ] Test jumper wires: Check connectors

### Breadboard Assembly
- [ ] Insert ESP32 across center gap
- [ ] Verify all pins properly seated
- [ ] Take photo of pin layout for reference
- [ ] Connect power rails (3.3V and GND)

### Display Connection
- [ ] Connect VCC to 3.3V (RED wire)
- [ ] Connect GND to GND (BLACK wire)
- [ ] Connect DIN to GPIO 23
- [ ] Connect CLK to GPIO 18
- [ ] Connect CS to GPIO 5
- [ ] Connect DC to GPIO 17
- [ ] Connect RST to GPIO 16
- [ ] Connect BUSY to GPIO 4
- [ ] Double-check all 8 connections
- [ ] Verify using 3.3V not 5V!

### Button Connection
- [ ] Connect Button 1: GPIO 32 to GND
- [ ] Connect Button 2: GPIO 33 to GND
- [ ] Connect Button 3: GPIO 25 to GND
- [ ] Connect Button 4: GPIO 26 to GND
- [ ] Connect Button 5: GPIO 27 to GND
- [ ] Label buttons temporarily

### Final Hardware Check
- [ ] Visual inspection of all connections
- [ ] No loose wires
- [ ] No shorts between wires
- [ ] All components secured
- [ ] Take photo for documentation

**Time Spent:** _____ minutes
**Issues Encountered:**
```





```

---

## Phase 4: Firmware Configuration

**Estimated Time:** 20-30 minutes

### Configuration File Setup
- [ ] Navigate to firmware folder
- [ ] Copy `config_example.h` to `config.h`
- [ ] Open `config.h` in text editor

### WiFi Configuration
- [ ] Find your computer's IP address
- [ ] Note your WiFi SSID (network name)
- [ ] Update WIFI_SSID in config.h
- [ ] Update WIFI_PASSWORD in config.h
- [ ] Verify credentials are correct

### Server Configuration
- [ ] Update SERVER_URL with your computer's IP
- [ ] Format: "http://192.168.1.XXX:3000"
- [ ] Ensure no trailing slash

### Device Configuration
- [ ] Set unique DEVICE_ID (e.g., "mom-device")
- [ ] Set DEVICE_NAME (e.g., "Mom's Messenger")
- [ ] Verify pin definitions match your wiring

### Button Customization (Optional)
- [ ] Customize BUTTON1_MESSAGE and BUTTON1_EMOJI
- [ ] Customize BUTTON2_MESSAGE and BUTTON2_EMOJI
- [ ] Customize BUTTON3_MESSAGE and BUTTON3_EMOJI
- [ ] Customize BUTTON4_MESSAGE and BUTTON4_EMOJI
- [ ] Customize BUTTON5_MESSAGE and BUTTON5_EMOJI

### Configuration Review
- [ ] Double-check all settings
- [ ] Save config.h file
- [ ] Keep backup copy of config.h

**Time Spent:** _____ minutes
**Device ID:** ____________________
**Server URL:** ____________________
**Notes:**
```





```

---

## Phase 5: Testing & Debugging

**Estimated Time:** 30-60 minutes

### Initial Firmware Upload
- [ ] Open `eink_messenger.ino` in Arduino IDE
- [ ] Verify `config.h` is in same folder
- [ ] Select correct board: "ESP32 Dev Module"
- [ ] Select correct COM port
- [ ] Click Verify (checkmark) - should compile
- [ ] Click Upload (arrow)
- [ ] Wait for "Done uploading" message

### Power & Connection Test
- [ ] Open Serial Monitor (115200 baud)
- [ ] Reset ESP32 (button or power cycle)
- [ ] Verify boot messages appear
- [ ] Check "WiFi connected!" message
- [ ] Note IP address assigned
- [ ] Verify "Device registered successfully"

### Display Test
- [ ] Display should show "E-Ink Messenger" on boot
- [ ] Then "Connecting..." during WiFi
- [ ] Finally "Ready! Press any button"
- [ ] Check display is clear and readable

### Button Test
- [ ] Press Button 1 - display shows "Sending..." then "Sent!"
- [ ] Press Button 2 - same confirmation
- [ ] Press Button 3 - same confirmation
- [ ] Press Button 4 - same confirmation
- [ ] Press Button 5 - same confirmation
- [ ] Check Serial Monitor for "Message sent" confirmations

### Server Communication Test
- [ ] Start server: `node server.js`
- [ ] Open web interface: http://localhost:3000
- [ ] Click "Devices" tab
- [ ] Verify device appears in list
- [ ] Check status shows "Online"
- [ ] Note message counts

### End-to-End Test (If Second Device Available)
- [ ] Build/configure second device with different DEVICE_ID
- [ ] Register second device
- [ ] Go to "Pair Devices" tab in web interface
- [ ] Pair the two devices
- [ ] Send message from Device 1 (press button)
- [ ] Verify Device 2 receives within 5 seconds
- [ ] Send message from Device 2
- [ ] Verify Device 1 receives

### Web Interface Test
- [ ] Click "Send Message" tab
- [ ] Select device from dropdown
- [ ] Choose emoji
- [ ] Enter test message
- [ ] Click "Send Message"
- [ ] Verify physical device receives message

**Time Spent:** _____ minutes
**Tests Passed:** ____/8
**Issues Found:**
```





```

---

## Phase 6: Troubleshooting (If Needed)

**Estimated Time:** Variable (0-120 minutes)

### Display Issues
- [ ] If blank: Check all 8 connections, especially BUSY pin
- [ ] If garbage: Try GxEPD2 example sketches first
- [ ] If ghosting: Normal, clears after full refresh
- [ ] Re-seat all display connections

### WiFi Issues
- [ ] Verify SSID and password (case-sensitive!)
- [ ] Confirm using 2.4GHz network (not 5GHz)
- [ ] Move closer to router
- [ ] Check Serial Monitor for specific error
- [ ] Try different WiFi network

### Server Issues
- [ ] Verify server is running (`node server.js`)
- [ ] Check SERVER_URL in config.h
- [ ] Ping server from another device
- [ ] Check firewall (allow port 3000)
- [ ] Verify same network as device

### Button Issues
- [ ] Check wiring: GPIO to GND
- [ ] Verify GPIO pin numbers in config.h
- [ ] Test buttons with multimeter
- [ ] Increase DEBOUNCE_DELAY if multiple triggers

### General Debugging
- [ ] Check Serial Monitor for errors
- [ ] Review firmware README troubleshooting section
- [ ] Review ASSEMBLY.md troubleshooting section
- [ ] Try power cycling device
- [ ] Re-upload firmware
- [ ] Check community forums

**Time Spent:** _____ minutes
**Problems Resolved:**
```





```

---

## Phase 7: Enclosure Build (Optional)

**Estimated Time:** 1-3 hours

### Enclosure Selection
- [ ] Choose enclosure type (3D print, project box, frame)
- [ ] Gather materials
- [ ] Gather tools (drill, saw, glue, etc.)

### 3D Printed Case
- [ ] Find or design STL files
- [ ] Print case parts (_____ hour print time)
- [ ] Remove supports
- [ ] Sand rough edges
- [ ] Test fit components

### Project Box Modification
- [ ] Mark display window location
- [ ] Mark button hole locations (5x 13mm)
- [ ] Mark USB port access
- [ ] Drill/cut display window
- [ ] Drill button holes
- [ ] Cut USB access slot
- [ ] Sand all edges smooth

### Picture Frame Build
- [ ] Remove glass and backing
- [ ] Prepare mounting board
- [ ] Cut button access holes
- [ ] Mount components
- [ ] Create button extensions
- [ ] Test fit in frame

### Component Installation
- [ ] Mount ESP32 (standoffs or hot glue)
- [ ] Mount display behind window
- [ ] Install buttons through holes
- [ ] Route wires neatly
- [ ] Secure loose components

### Final Assembly
- [ ] Test all functions before closing
- [ ] Close enclosure
- [ ] Secure with screws/fasteners
- [ ] Apply labels (if desired)
- [ ] Add wall mount (if applicable)

**Time Spent:** _____ minutes
**Enclosure Type:** ____________________
**Notes:**
```





```

---

## Phase 8: Deployment & Family Training

**Estimated Time:** 30-60 minutes

### Server Deployment
- [ ] Decide on server location (PC, Raspberry Pi, cloud)
- [ ] Set up auto-start (systemd service or similar)
- [ ] Test server restarts automatically
- [ ] Document server access info

### Device Placement
- [ ] Choose location (kitchen, bedroom, etc.)
- [ ] Ensure WiFi coverage
- [ ] Connect power
- [ ] Verify device comes online
- [ ] Check web dashboard shows online

### Family Training
- [ ] Demonstrate pressing each button
- [ ] Show what happens on other device
- [ ] Explain status indicators
- [ ] Practice sending messages together
- [ ] Answer questions

### Documentation
- [ ] Print button reference card
- [ ] Post server URL somewhere accessible
- [ ] Save device IDs and config
- [ ] Document any customizations
- [ ] Create backup of config files

### Multi-Device Setup (If Applicable)
- [ ] Build additional devices (repeat Phases 3-6)
- [ ] Assign unique DEVICE_IDs
- [ ] Register all devices
- [ ] Create all desired pairings
- [ ] Test message routing between all pairs

**Time Spent:** _____ minutes
**Devices Deployed:** _____
**Pairings Created:** _____
**Notes:**
```





```

---

## Phase 9: Long-Term Maintenance

### Week 1 Checklist
- [ ] Check all devices daily
- [ ] Encourage family to use
- [ ] Monitor server logs
- [ ] Address any issues promptly
- [ ] Note usage patterns

### Month 1 Checklist
- [ ] Clean displays
- [ ] Check all connections (breadboard)
- [ ] Review message statistics
- [ ] Gather family feedback
- [ ] Adjust messages if needed

### Ongoing Maintenance
- [ ] Monthly: Restart all devices
- [ ] Monthly: Check server logs
- [ ] Quarterly: Update firmware if available
- [ ] Yearly: Replace batteries (if applicable)

**Notes:**
```





```

---

## Project Summary

### Time Tracking

| Phase | Estimated | Actual | Notes |
|-------|-----------|--------|-------|
| Planning | 30-60 min | _____ | _____ |
| Ordering | 15-30 min | _____ | _____ |
| Software Setup | 30-45 min | _____ | _____ |
| Assembly | 45-90 min | _____ | _____ |
| Configuration | 20-30 min | _____ | _____ |
| Testing | 30-60 min | _____ | _____ |
| Troubleshooting | 0-120 min | _____ | _____ |
| Enclosure | 1-3 hours | _____ | _____ |
| Deployment | 30-60 min | _____ | _____ |
| **TOTAL** | **4-8 hours** | **_____** | |

### Cost Tracking

| Category | Budgeted | Actual | Variance |
|----------|----------|--------|----------|
| ESP32 boards | $_____ | $_____ | $_____ |
| Displays | $_____ | $_____ | $_____ |
| Components | $_____ | $_____ | $_____ |
| Enclosures | $_____ | $_____ | $_____ |
| Tools | $_____ | $_____ | $_____ |
| Shipping | $_____ | $_____ | $_____ |
| **TOTAL** | **$_____** | **$_____** | **$_____** |

---

## Lessons Learned

### What Went Well
```






```

### What Was Challenging
```






```

### What I'd Do Differently
```






```

### Tips for Next Build
```






```

---

## Device Inventory

### Device 1
- **ID:** ____________________
- **Name:** ____________________
- **Location:** ____________________
- **User:** ____________________
- **Status:** ⬜ Active ⬜ Testing ⬜ Retired
- **Build Date:** ____________________
- **Notes:** ____________________

### Device 2
- **ID:** ____________________
- **Name:** ____________________
- **Location:** ____________________
- **User:** ____________________
- **Status:** ⬜ Active ⬜ Testing ⬜ Retired
- **Build Date:** ____________________
- **Notes:** ____________________

### Device 3
- **ID:** ____________________
- **Name:** ____________________
- **Location:** ____________________
- **User:** ____________________
- **Status:** ⬜ Active ⬜ Testing ⬜ Retired
- **Build Date:** ____________________
- **Notes:** ____________________

### Device 4
- **ID:** ____________________
- **Name:** ____________________
- **Location:** ____________________
- **User:** ____________________
- **Status:** ⬜ Active ⬜ Testing ⬜ Retired
- **Build Date:** ____________________
- **Notes:** ____________________

---

## Pairing Map

Draw your device pairing relationships:

```
Example:

    Mom's Device ←→ Dad's Device
         ↕              ↕
    Kids' Device ←→ Kitchen Display


Your Network:











```

---

## Customization Log

Track your custom configurations:

### Button Messages
**Device:** ____________________
```
Button 1: ____________________
Button 2: ____________________
Button 3: ____________________
Button 4: ____________________
Button 5: ____________________
```

**Device:** ____________________
```
Button 1: ____________________
Button 2: ____________________
Button 3: ____________________
Button 4: ____________________
Button 5: ____________________
```

### Code Modifications
```








```

### Hardware Modifications
```








```

---

## Success Criteria

✅ **Project Complete When:**
- [ ] All devices built and functional
- [ ] All devices registered and online
- [ ] All desired pairings created
- [ ] Family trained and using successfully
- [ ] Messages routing correctly
- [ ] Server running reliably
- [ ] All documentation complete
- [ ] Family loves it! ❤️

---

## Future Enhancements

Ideas for v2.0:
```
□ Add battery power
□ Build enclosures
□ Add more devices
□ Customize for specific family needs
□ Add sound alerts
□ Integrate with home automation
□ Create mobile app interface
□ Add photo/drawing capability
□ 









```

---

## Resources Used

Documentation:
- [ ] QUICKSTART.md
- [ ] HARDWARE.md
- [ ] SHOPPING.md
- [ ] ASSEMBLY.md
- [ ] USAGE.md
- [ ] firmware/README.md
- [ ] backend/README.md

External Resources:
```






```

---

## Completion

**Project Start Date:** ____________________
**Project Complete Date:** ____________________
**Total Build Time:** _____ hours
**Total Cost:** $_____
**Devices Built:** _____
**Status:** ⬜ In Progress ⬜ Complete ⬜ Deployed ⬜ In Use

---

**🎉 Congratulations on completing your E-Ink Family Messenger build!**

**Share your success:**
- Post photos of your build
- Share your custom messages
- Help others in the community
- Iterate and improve!

**Stay connected!** ❤️

---

*Last Updated: 2026-08-15*
