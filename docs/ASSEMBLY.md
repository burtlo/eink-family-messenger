# E-Ink Family Messenger - Assembly Guide

Step-by-step instructions for building your E-Ink Family Messenger, from breadboard prototype to finished device.

## Table of Contents

- [Before You Start](#before-you-start)
- [Tools Required](#tools-required)
- [Assembly Steps](#assembly-steps)
- [Testing Each Component](#testing-each-component)
- [Permanent Build Options](#permanent-build-options)
- [Enclosure Assembly](#enclosure-assembly)
- [Troubleshooting](#troubleshooting)

---

## Before You Start

### Safety First

⚠️ **Important Safety Notes:**
- E-ink displays require 3.3V (5V will damage them!)
- LiPo batteries can be dangerous if mishandled
- Never short circuit power connections
- Work in a well-lit, static-free area
- Disconnect power before making changes

### Preparation

✅ **Before Assembly:**
1. Read through entire guide once
2. Lay out all components
3. Verify all parts are present
4. Charge devices (if applicable)
5. Clear workspace

### Time Requirements

| Build Type | Time Required |
|------------|---------------|
| Breadboard prototype | 45 minutes |
| Testing & debugging | 30 minutes |
| Permanent perfboard | 2-3 hours |
| Enclosure assembly | 1-2 hours |
| **Total First Build** | **3-5 hours** |

**Note:** Second device builds go much faster (~1 hour)

---

## Tools Required

### Essential Tools

| Tool | Purpose | Can Substitute? |
|------|---------|-----------------|
| Computer | Programming | No |
| USB cable | Programming & power | No |
| None! | Breadboard needs no tools | - |

### Helpful Tools

| Tool | Purpose | Priority |
|------|---------|----------|
| Multimeter | Testing connections | High |
| Wire strippers | Clean connections | Medium |
| Flush cutters | Trimming wires | Medium |
| Small screwdriver | Enclosure assembly | Low |
| Masking tape | Temporary holding | Low |

### For Permanent Build

| Tool | Purpose |
|------|---------|
| Soldering iron | Permanent connections |
| Solder (60/40 or lead-free) | Joining components |
| Sponge or brass wool | Tip cleaning |
| Helping hands / third hand | Holding components |
| Desoldering pump | Fixing mistakes |
| Wire strippers | Preparing wires |

---

## Assembly Steps

### Step 1: Inspect Components (5 minutes)

#### Check ESP32 Board

✅ Verify:
- [ ] No physical damage
- [ ] All pins present and straight
- [ ] USB port intact
- [ ] No burn marks or corrosion

**Test:** Connect to computer via USB
- Power LED should light up
- Computer should detect device

#### Check E-Ink Display

✅ Verify:
- [ ] Screen clean, no scratches
- [ ] Ribbon cable secure
- [ ] PCB mounting holes intact
- [ ] No bent pins

**Warning:** Don't remove protective film until final assembly!

#### Check Buttons

✅ Test with multimeter:
- Set to continuity mode
- Touch probes to opposite pins
- Should beep only when pressed

#### Check Wires

✅ Verify:
- [ ] Connectors fit firmly on pins
- [ ] No bent or damaged pins
- [ ] Sufficient quantity (need 13)

---

### Step 2: Breadboard Setup (10 minutes)

#### Insert ESP32

1. **Position breadboard** with notch/gap in center
2. **Straddle ESP32** across center gap
3. **Press firmly** but gently until seated
4. **Verify** - Each pin should be in its own hole

```
Breadboard Layout:
═════════════════════════════════
     a b c d e   f g h i j
  1  ○ ○ ○ ○ ○   ○ ○ ○ ○ ○
  2  ○ ○ ○ ○ ○   ○ ○ ○ ○ ○
     [ESP32 pins here]
     ┌─────────┐
  10 ┤         ├ (across gap)
  20 ┤ ESP32   ├
  30 ┤         ├
     └─────────┘
═════════════════════════════════
```

**Tip:** Take a photo of the pin layout for reference!

#### Power Rails Setup

Most breadboards have power rails marked + and -:

```
+  ─ ─ ─ ─ ─ ─ ─  (3.3V rail)
-  ─ ─ ─ ─ ─ ─ ─  (GND rail)
```

Connect power:
1. 3.3V pin → + rail (red wire)
2. GND pin → - rail (black wire)

**Important:** Use 3.3V, NOT 5V for e-ink!

---

### Step 3: Connect E-Ink Display (15 minutes)

#### Pin Mapping Reference

Print or keep this handy:

| E-Ink Pin | ESP32 Pin | Wire Color Suggestion |
|-----------|-----------|----------------------|
| VCC | 3.3V | Red |
| GND | GND | Black |
| DIN | GPIO 23 | Orange |
| CLK | GPIO 18 | Yellow |
| CS | GPIO 5 | Green |
| DC | GPIO 17 | Blue |
| RST | GPIO 16 | Purple |
| BUSY | GPIO 4 | White |

#### Connection Procedure

**Recommended Order (helps troubleshooting):**

1. **Power First** (can test immediately)
   - VCC → 3.3V (via power rail)
   - GND → GND (via power rail)

2. **SPI Communication**
   - DIN → GPIO 23
   - CLK → GPIO 18
   - CS → GPIO 5

3. **Control Signals**
   - DC → GPIO 17
   - RST → GPIO 16
   - BUSY → GPIO 4

#### Visual Wiring Guide

```
E-Ink Display (Back View)        ESP32 Board
┌──────────────────┐             ┌──────────┐
│ ┌─────────────┐  │             │          │
│ │ PIN HEADER  │  │             │   3.3V───┼─[Red]──────VCC
│ └─────────────┘  │             │   GND────┼─[Black]────GND
│  1 2 3 4 5 6 7 8 │             │   G23────┼─[Orange]───DIN
└──────────────────┘             │   G18────┼─[Yellow]───CLK
                                 │   G5─────┼─[Green]────CS
Pin 1 = VCC                      │   G17────┼─[Blue]─────DC
Pin 2 = GND                      │   G16────┼─[Purple]───RST
Pin 3 = DIN                      │   G4─────┼─[White]────BUSY
Pin 4 = CLK                      │          │
Pin 5 = CS                       └──────────┘
Pin 6 = DC
Pin 7 = RST
Pin 8 = BUSY
```

#### Double-Check Connections

**Before powering on:**

✅ Checklist:
- [ ] 3.3V to VCC (NOT 5V!)
- [ ] GND to GND
- [ ] All 8 connections secure
- [ ] No crossed wires
- [ ] Wires not touching

**Common Mistakes:**
- ❌ Using 5V instead of 3.3V
- ❌ Swapping DC and RST
- ❌ Loose jumper wire connections
- ❌ Wrong GPIO pins

---

### Step 4: Connect Buttons (10 minutes)

#### Button Wiring Scheme

Each button connects between GPIO and GND:

```
ESP32                    Buttons              GND Rail
GPIO32 ──────────────── [Button 1] ──────────── GND
GPIO33 ──────────────── [Button 2] ──────────── GND
GPIO25 ──────────────── [Button 3] ──────────── GND
GPIO26 ──────────────── [Button 4] ──────────── GND
GPIO27 ──────────────── [Button 5] ──────────── GND
```

#### Button Pin Configuration

4-pin tactile buttons have 2 pairs of connected pins:

```
Button Pins (Top View):
┌─────────┐
│ 1     2 │
│  [  ]   │  1-2 connected
│ 3     4 │  3-4 connected
└─────────┘

When pressed: 1-3 and 2-4 connect
```

**Wiring:** Use either pin 1 or 2 for GPIO, pin 3 or 4 for GND

#### Breadboard Button Layout

```
Breadboard:
═══════════════════════════════
GPIO32 ●─────[BTN1]─────● GND
GPIO33 ●─────[BTN2]─────● GND
GPIO25 ●─────[BTN3]─────● GND
GPIO26 ●─────[BTN4]─────● GND
GPIO27 ●─────[BTN5]─────● GND
═══════════════════════════════
```

**Tip:** Space buttons apart for easier pressing during testing

#### Button Labels

Label your buttons to remember which is which:

```
[BTN 1] - I love you ❤️
[BTN 2] - Thinking of you
[BTN 3] - On my way home
[BTN 4] - Call me
[BTN 5] - Good night
```

Use masking tape and marker for temporary labels.

---

### Step 5: Final Assembly Check (5 minutes)

#### Visual Inspection

Look for:
- [ ] All connections secure
- [ ] No loose wires
- [ ] No crossed connections
- [ ] Buttons properly seated
- [ ] Display ribbon cable connected
- [ ] Power rails correctly connected

#### Connection Verification

**Use multimeter (if available):**

1. **Check Power Rails**
   - Measure 3.3V rail to GND: Should read ~3.3V
   - If 0V: Check power connections

2. **Check Button Continuity**
   - Set multimeter to continuity
   - Touch GPIO and GND sides
   - Should beep only when pressed

3. **Check No Shorts**
   - Power off
   - Check 3.3V to GND resistance
   - Should be >1kΩ (not 0Ω)

#### Pre-Power Checklist

**Before connecting USB:**

- [ ] All 8 display connections made
- [ ] Using 3.3V (not 5V) for display
- [ ] All 5 buttons connected
- [ ] No loose wires
- [ ] No visible shorts
- [ ] Workspace clear of metal objects

---

## Testing Each Component

### Test 1: Power and WiFi (10 minutes)

#### Upload Test Sketch

**Before full firmware, test basic functionality:**

```cpp
// Simple test sketch
void setup() {
  Serial.begin(115200);
  Serial.println("ESP32 Power Test");
  
  // Test WiFi
  WiFi.begin("YOUR_SSID", "YOUR_PASS");
  int attempts = 0;
  while (WiFi.status() != WL_CONNECTED && attempts < 20) {
    delay(500);
    Serial.print(".");
    attempts++;
  }
  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("\nWiFi OK!");
  } else {
    Serial.println("\nWiFi FAILED");
  }
}

void loop() {
  delay(1000);
}
```

**Expected Serial Output:**
```
ESP32 Power Test
..........
WiFi OK!
```

**If Failed:**
- Check WiFi credentials
- Check antenna (built into ESP32)
- Move closer to router

---

### Test 2: Display Functionality (10 minutes)

#### Use GxEPD2 Example

**Before running full firmware:**

1. Open Arduino IDE
2. File → Examples → GxEPD2 → GxEPD2_Example
3. Select your display model (GxEPD2_290)
4. Upload

**Expected Result:**
- Display should show example graphics
- Multiple test patterns
- Text in various fonts

**If Failed:**
- See Display Troubleshooting section below
- Check all 8 connections
- Verify 3.3V power
- Check BUSY pin (critical!)

#### Simple Display Test

```cpp
#include <GxEPD2_BW.h>
GxEPD2_BW<GxEPD2_290, GxEPD2_290::HEIGHT> display(GxEPD2_290(5, 17, 16, 4));

void setup() {
  display.init(115200);
  display.setRotation(1);
  display.setTextColor(GxEPD_BLACK);
  
  display.setFullWindow();
  display.firstPage();
  do {
    display.fillScreen(GxEPD_WHITE);
    display.setCursor(10, 50);
    display.print("Display Test OK!");
  } while (display.nextPage());
}

void loop() {}
```

---

### Test 3: Button Functionality (5 minutes)

#### Button Test Sketch

```cpp
const int buttons[] = {32, 33, 25, 26, 27};
const int numButtons = 5;

void setup() {
  Serial.begin(115200);
  Serial.println("Button Test");
  
  for (int i = 0; i < numButtons; i++) {
    pinMode(buttons[i], INPUT_PULLUP);
  }
}

void loop() {
  for (int i = 0; i < numButtons; i++) {
    if (digitalRead(buttons[i]) == LOW) {
      Serial.printf("Button %d pressed!\n", i + 1);
      delay(200); // Debounce
    }
  }
}
```

**Test Each Button:**
- Press button 1 → "Button 1 pressed!"
- Press button 2 → "Button 2 pressed!"
- etc.

**If Failed:**
- Check GPIO pin numbers
- Verify button connections
- Test button with multimeter

---

### Test 4: Full System Integration (10 minutes)

#### Upload Full Firmware

1. Configure `config.h` with your settings
2. Upload `eink_messenger.ino`
3. Open Serial Monitor (115200 baud)

**Expected Boot Sequence:**
```
=== E-Ink Family Messenger ===
Firmware Version: 1.0.0
Initializing e-ink display...
Display initialized
Initializing buttons...
Button 1 on pin 32: 'I love you! ❤️'
Button 2 on pin 33: 'Thinking of you'
Button 3 on pin 25: 'On my way home'
Button 4 on pin 26: 'Call me when free'
Button 5 on pin 27: 'Good night! 😴'
Buttons initialized
Connecting to WiFi: YourNetwork
..........
WiFi connected!
IP address: 192.168.1.150
Registering device with server...
Device registered successfully
Setup complete. Device ready.
```

#### Test Button → Display → Server

1. **Press Button 1**
   - Display shows: "Sending..."
   - Then: "Sent! I love you!"
   - Serial: "Message sent successfully"

2. **Check Server**
   - Open web interface
   - Verify message in logs
   - Check device shows as online

3. **Test Reception**
   - Send message from web interface
   - Device should receive within 5 seconds
   - Display shows message and emoji

**If Any Test Fails:** See Troubleshooting section

---

## Permanent Build Options

### Option 1: Keep on Breadboard

**Pros:**
- ✅ Easy to modify
- ✅ No soldering needed
- ✅ Can reuse components

**Cons:**
- ❌ Connections can come loose
- ❌ Takes more space
- ❌ Less durable

**Best For:** Testing, temporary installations

---

### Option 2: Perfboard/Stripboard

**Materials Needed:**
- Perfboard (70x90mm or larger)
- Solid core wire (22 AWG)
- Solder
- Header pins

**Time:** 2-3 hours

#### Layout Planning

1. **Position Components:**
   ```
   ┌──────────────────────────┐
   │  [Display]               │
   │                          │
   │  [ESP32 Socket]          │
   │                          │
   │  [BTN][BTN][BTN][BTN][BTN]│
   └──────────────────────────┘
   ```

2. **Mark Mounting Holes:**
   - Display: M2.5 holes
   - ESP32: Header socket
   - Buttons: 4 holes each

3. **Plan Wire Routes:**
   - Power on top edge
   - Ground on bottom edge
   - Signals in between

#### Soldering Steps

1. **Install Header Sockets** (for ESP32)
   - Place socket on perfboard
   - Solder one pin
   - Check alignment
   - Solder remaining pins

2. **Install Buttons**
   - Push through holes
   - Solder on back
   - Clip excess leads

3. **Wire Power Rails**
   - Run 3.3V along top
   - Run GND along bottom
   - Use continuous wire where possible

4. **Wire Signal Connections**
   - Follow your schematic
   - Keep wires low profile
   - Test continuity after each connection

5. **Mount Display**
   - Use M2.5 standoffs
   - Connect with short jumpers
   - Secure ribbon cable

**Soldering Tips:**
- Clean tip frequently
- Use flux for better flow
- Heat the pad, not the solder
- Check for cold joints
- Test each connection

---

### Option 3: Custom PCB

**For Advanced Builders:**

Design a custom PCB using:
- KiCad (free)
- EasyEDA (web-based)
- Eagle (professional)

**Order from:**
- JLCPCB (~$5 for 5 boards)
- PCBWay
- OSH Park

**Advantages:**
- Professional appearance
- Most reliable
- Easy replication

**Time Investment:**
- Design: 4-8 hours
- Ordering: 1-2 weeks
- Assembly: 1-2 hours

---

## Enclosure Assembly

### Option 1: 3D Printed Case

#### Design Considerations

**Must Include:**
- Display viewing window
- Button access (holes or extended buttons)
- USB port access
- Ventilation (small slots)
- Mounting method (wall/stand)

**Optional:**
- LED light pipe
- Battery compartment
- Cable routing channels

#### Assembly Steps

1. **Print Parts** (4-8 hours print time)
   - Front panel
   - Back case
   - Button extensions (if used)
   - Stand/mount

2. **Post-Processing**
   - Remove support material
   - Sand rough edges
   - Test fit all parts

3. **Install Components**
   - Secure ESP32 with screws or standoffs
   - Mount display from behind
   - Install buttons (glue or press-fit)

4. **Final Assembly**
   - Route wires neatly
   - Close enclosure
   - Secure with screws

**Files:** Check Thingiverse for existing designs or create your own

---

### Option 2: Project Box Modification

#### Materials

- Plastic project box (100x68x50mm)
- Clear acrylic (for display window)
- Drill with bits
- Hot glue or epoxy
- Sandpaper

#### Modification Steps

1. **Mark Openings**
   - Display window (centered)
   - Button holes (5x 13mm)
   - USB port (10x5mm slot)

2. **Cut Display Window**
   - Mark rectangle (65x25mm)
   - Drill corner holes
   - Cut with hobby knife or rotary tool
   - Sand edges smooth

3. **Drill Button Holes**
   - Mark positions
   - Use step drill (13mm)
   - Smooth edges

4. **Cut USB Access**
   - Side or back panel
   - File to perfect fit

5. **Prepare Acrylic Window**
   - Cut clear acrylic to size
   - Glue from inside
   - Ensure flush with display

6. **Mount Components**
   - ESP32 on back panel (hot glue or standoffs)
   - Buttons through holes
   - Display behind window

7. **Close Box**
   - Verify all connections
   - Secure lid with screws

---

### Option 3: Picture Frame Build

**Perfect for Wall Mount!**

#### Materials

- 5x7" picture frame
- Backing board (cardboard or foamcore)
- Hot glue
- Velcro strips

#### Assembly

1. **Remove Frame Glass & Backing**

2. **Prepare Backing Board**
   - Cut to fit frame
   - Mark component positions
   - Cut button holes

3. **Mount Components**
   - Hot glue ESP32 to back
   - Mount display facing forward
   - Buttons along bottom or side

4. **Create Button Extensions**
   - Use popsicle sticks or plastic
   - Glue to buttons
   - Extend to frame edge

5. **Reassemble Frame**
   - Secure backing
   - Test button access
   - Hang on wall

**Appearance:**
- Looks like digital art when idle
- Messages appear like changing picture
- Blends with home decor

---

## Troubleshooting

### Display Issues

#### Problem: Display shows nothing

**Check:**
1. Power connections (3.3V, GND)
2. All 8 wires connected
3. BUSY pin especially critical
4. Try GxEPD2 example first

**Test:**
```cpp
// Add to setup():
Serial.println(digitalRead(4)); // BUSY pin
// Should print 0 or 1, not random values
```

#### Problem: Display shows garbage

**Causes:**
- Wrong display model in code
- Incorrect pin assignments
- SPI clock too fast
- Loose connections

**Fix:**
- Verify GxEPD2_290 in code
- Double-check all pin numbers
- Reseat all connections
- Try lower SPI speed

#### Problem: Display shows ghosts

**Solution:**
- Normal on first power-up
- Full refresh clears ghosts
- Add `display.clearScreen()` in setup

---

### Button Issues

#### Problem: Button doesn't respond

**Check:**
1. Button wired GPIO to GND
2. Correct GPIO pin number
3. Button working (test with multimeter)
4. Internal pull-up enabled (INPUT_PULLUP)

#### Problem: Button triggers multiple times

**Solution:**
- Increase debounce delay
- Check button quality
- Add hardware debounce (0.1µF capacitor)

#### Problem: Wrong button detected

**Fix:**
- Verify pin numbers match config.h
- Check for shorts between GPIOs
- Test one button at a time

---

### WiFi Issues

#### Problem: Won't connect to WiFi

**Check:**
1. SSID and password correct (case-sensitive!)
2. WiFi is 2.4GHz (ESP32 doesn't support 5GHz)
3. Router not blocking new devices
4. Signal strength (move closer)

**Test:**
```cpp
Serial.println(WiFi.SSID()); // Should print your network name
Serial.println(WiFi.RSSI()); // Signal strength (higher = better)
```

#### Problem: WiFi connects then disconnects

**Solutions:**
- Use better power supply (need 500mA+)
- Reduce TX power: `WiFi.setTxPower(WIFI_POWER_11dBm);`
- Check router logs for errors

---

### Server Communication

#### Problem: Can't register with server

**Check:**
1. Server is running
2. SERVER_URL correct (no trailing slash)
3. Firewall not blocking port 3000
4. Computer and ESP32 on same network

**Test:**
```bash
# On computer:
ping 192.168.1.150  # ESP32's IP

# From ESP32 network:
curl http://192.168.1.100:3000/api/health
```

---

### Power Issues

#### Problem: ESP32 won't power on

**Check:**
- USB cable supports data (not charge-only)
- Try different USB port
- Check for damaged USB connector
- Try different computer

#### Problem: Random resets

**Causes:**
- Insufficient power
- Loose USB connection
- Brown-out during WiFi transmit

**Solutions:**
- Use 1A+ power supply
- Add decoupling capacitor (100µF) on VIN
- Check all power connections secure

---

## Next Steps

After successful assembly:

1. ✅ Run all tests
2. ✅ Upload final firmware
3. ✅ Configure settings
4. ✅ Build enclosure (optional)
5. ✅ Deploy and use!

Proceed to [USAGE.md](USAGE.md) for daily operation guide.

---

**Congratulations on completing your build!** 🎉

Share your creation and help others in the community!
