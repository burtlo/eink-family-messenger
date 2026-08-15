# E-Ink Family Messenger - Hardware Guide

Complete hardware specifications, component selection, wiring diagrams, and purchasing guide.

## Table of Contents

- [Bill of Materials](#bill-of-materials)
- [Component Details](#component-details)
- [Display Options](#display-options)
- [Power Options](#power-options)
- [Wiring Diagrams](#wiring-diagrams)
- [Enclosure Ideas](#enclosure-ideas)
- [Cost Analysis](#cost-analysis)

---

## Bill of Materials

### Essential Components (Per Device)

| # | Component | Specifications | Qty | Est. Cost |
|---|-----------|---------------|-----|-----------|
| 1 | ESP32 Development Board | ESP32-DevKitC or NodeMCU-32S | 1 | $6-10 |
| 2 | E-Ink Display | Waveshare 2.9" 296x128, B/W | 1 | $15-25 |
| 3 | Push Buttons | 6x6mm momentary tactile | 5 | $3-5 |
| 4 | Jumper Wires | Female-to-Female, 20cm | 15 | $3-5 |
| 5 | Micro USB Cable | Data + Power | 1 | $3-5 |
| 6 | Breadboard | 400 or 830 tie-points | 1 | $3-5 |
| **TOTAL** | | | | **$33-55** |

### Optional Components

| # | Component | Purpose | Est. Cost |
|---|-----------|---------|-----------|
| 7 | LiPo Battery | 3.7V 1000-2000mAh with JST connector | $8-12 |
| 8 | TP4056 Charger Module | USB charging for LiPo | $2-3 |
| 9 | Slide Switch | Power on/off | $1-2 |
| 10 | Project Enclosure | Plastic case | $5-15 |
| 11 | USB Power Adapter | 5V 1A wall adapter | $5-10 |
| 12 | Perfboard/PCB | For permanent assembly | $3-8 |
| 13 | M2.5 Standoffs | Display mounting | $3-5 |
| 14 | Heat Shrink Tubing | Wire insulation | $3-5 |

---

## Component Details

### 1. ESP32 Development Board

**Recommended Models:**
- **ESP32-DevKitC** (Espressif official)
- **NodeMCU-32S**
- **DOIT ESP32 DEVKIT V1**

**Required Specifications:**
- CPU: ESP32 dual-core 240MHz
- Flash: 4MB minimum
- WiFi: 2.4GHz 802.11 b/g/n
- Bluetooth: 4.2 (not used in this project)
- GPIO pins: 30+ available
- USB: Micro USB or USB-C for programming

**Key Features to Look For:**
- ✅ Built-in USB-to-serial converter (CP2102 or CH340)
- ✅ Voltage regulator (AMS1117 for 3.3V)
- ✅ Reset and Boot buttons
- ✅ Breadboard-friendly pin spacing
- ✅ Power LED indicator

**Avoid:**
- ESP8266 (older, less powerful)
- ESP32-S2 (different pinout)
- Boards without USB interface

**Where to Buy:**
- Amazon: $8-12 (Prime shipping)
- AliExpress: $4-6 (slow ship)
- SparkFun/Adafruit: $10-15 (quality guaranteed)

---

### 2. E-Ink Display

**Recommended Model:**
**Waveshare 2.9" E-Paper Display Module**
- Resolution: 296x128 pixels
- Colors: Black and White
- Interface: SPI
- Partial refresh: Yes (some models)
- Power: 3.3V

**Display Characteristics:**
- **Refresh time:** 2-4 seconds (full refresh)
- **Power consumption:** Near-zero when idle
- **Viewing angle:** 170° (like paper)
- **Sunlight readable:** Yes, excellent
- **No backlight:** Read in daylight, needs light at night

**Compatible Models:**
| Model | Size | Resolution | Price | Notes |
|-------|------|------------|-------|-------|
| 2.9" V1/V2 | 2.9" | 296x128 | $15-20 | Most common, well supported |
| 2.13" V2 | 2.13" | 250x122 | $12-18 | Smaller, cheaper |
| 4.2" V2 | 4.2" | 400x300 | $25-35 | Larger text, easier to read |
| 7.5" V2 | 7.5" | 800x480 | $45-65 | Wall-mount option |

**Color Options:**
- **Black/White (BW):** Best for this project, faster refresh
- **Three-color (BWR/BWY):** Slower refresh, not recommended
- **Grayscale:** More expensive, not needed

**Pin Configuration:**
```
Waveshare 2.9" Pinout:
┌─────────────────┐
│  VCC  (3.3V)    │
│  GND  (Ground)  │
│  DIN  (MOSI)    │
│  CLK  (SCK)     │
│  CS   (Chip Sel)│
│  DC   (Data/Cmd)│
│  RST  (Reset)   │
│  BUSY (Status)  │
└─────────────────┘
```

**Important Notes:**
- ⚠️ **Must use 3.3V** (5V will damage the display!)
- ✅ Built-in level shifters (if present) allow 5V logic
- ✅ Some models include SD card slot (not used)

**Where to Buy:**
- Waveshare Official Store (AliExpress)
- Amazon (faster shipping, slight markup)
- Local electronics suppliers

---

### 3. Push Buttons

**Specifications:**
- **Type:** Momentary tactile switch (normally open)
- **Size:** 6x6mm or 12x12mm
- **Mounting:** Through-hole (THT)
- **Actuation force:** 160-260gf
- **Travel:** 0.25-0.5mm
- **Pins:** 4 pins (2 pairs internally connected)

**Recommended:**
- 12x12mm buttons - Easier to press, better for elderly
- 6x6mm buttons - More compact, cheaper

**Button Colors (Optional):**
Helps identify functions:
- Red → Love/Emergency
- Blue → General message
- Green → Arrival/OK
- Yellow → Call/Attention
- White → Night/Sleep

**Wiring:**
```
┌───────┐
│ Button│
│  [  ]  │
└┬─────┬┘
 │     │
GPIO   GND
```

**Testing Buttons:**
Use multimeter in continuity mode - should beep when pressed.

**Alternative Options:**
- Arcade buttons (larger, more satisfying)
- Capacitive touch sensors (no moving parts)
- Mechanical keyboard switches (tactile feedback)

---

### 4. Jumper Wires

**Specifications:**
- **Type:** Female-to-Female (F-F)
- **Length:** 20cm (flexible enough for breadboard)
- **Gauge:** 22-26 AWG
- **Quantity:** Need 13 wires minimum

**Wire Count Breakdown:**
- Display: 8 wires
- Buttons: 5 wires
- Total: 13 wires (buy 20-40 pack)

**Color Coding Suggestion:**
- Red → 3.3V/VCC
- Black → GND
- Other colors → Signal/GPIO

**Quality Tips:**
- ✅ Flexible silicone insulation (easier to work with)
- ✅ Dupont connectors (standard)
- ❌ Avoid stiff PVC wires (harder to route)

**For Permanent Build:**
- Use solid core wire (22 AWG) for perfboard
- Use stranded wire for enclosure (more flexible)
- Heat shrink tubing for exposed connections

---

### 5. Micro USB Cable

**Requirements:**
- **Must support data transfer** (not charge-only!)
- **USB 2.0** (USB 3.0 also works)
- **Length:** 1-2 meters ideal

**Testing:**
- Charge-only cables won't allow programming
- Test by connecting to computer - ESP32 should appear as COM port

**Power Requirements:**
- ESP32: ~80-240mA (typical during WiFi)
- E-Ink refresh: ~100-300mA peak
- Total: 500mA USB port sufficient

---

### 6. Breadboard

**Specifications:**
- **Solderless breadboard**
- **Size:** 400 or 830 tie-points
- **Dual power rails** (recommended)

**Layout Example:**
```
Power Rails
+  -
═══════════════════
   a b c d e f g h
 1 ○ ○ ○ ○ ○ ○ ○ ○
 2 ○ ○ ○ ○ ○ ○ ○ ○
   [ESP32 here]
═══════════════════
+  -
```

**Tips:**
- 400-point sufficient for single device
- 830-point better for testing with extra space
- Transparent backing helps see connections

---

## Display Options

### Size Comparison

| Display | Dimensions | Best For | Readability |
|---------|------------|----------|-------------|
| 1.54" | 36 x 48mm | Wearable | Small text |
| 2.13" | 48 x 24mm | Compact | Medium text |
| 2.9" | 67 x 29mm | **Recommended** | Good text |
| 4.2" | 85 x 64mm | Desktop | Large text |
| 7.5" | 163 x 97mm | Wall mount | Very large |

### Display Technology

**Partial Refresh:**
- Faster updates (1-2 seconds)
- Less flicker
- Not all models support it
- V2 displays generally better

**Full Refresh:**
- Slower (2-4 seconds)
- Eliminates ghosting
- Universal support
- What we use in this project

### Display Viewing

**Font Size Guidance (2.9" display):**
- 9pt font: ~20 words visible
- 12pt font: ~15 words visible
- 18pt font: ~8-10 words visible

**Emoji Size:**
- 18pt-24pt recommended
- Clearly visible from 1-2 meters

---

## Power Options

### Option 1: USB Power (Simplest)

**Components:**
- USB power adapter (5V 1A)
- Micro USB cable
- Always-on power

**Pros:**
- ✅ Simplest setup
- ✅ No battery management
- ✅ Always powered

**Cons:**
- ❌ Requires wall outlet
- ❌ Cable visible
- ❌ Not portable

**Best For:** Desktop/table placement

---

### Option 2: USB Battery Bank

**Components:**
- USB battery bank (10,000mAh+)
- Micro USB cable

**Pros:**
- ✅ Easy setup
- ✅ Long runtime (weeks)
- ✅ Rechargeable

**Cons:**
- ❌ Bulky
- ❌ Some banks auto-shutoff (low current)
- ❌ Separate charging

**Best For:** Testing, temporary installations

---

### Option 3: LiPo Battery (Advanced)

**Components:**
- 3.7V LiPo battery (1000-2000mAh)
- TP4056 charging module
- Slide switch
- Protection circuit (usually built into battery)

**Wiring:**
```
[Battery] → [TP4056] → [Switch] → [ESP32 VIN]
              ↓
           [USB Port]
```

**Battery Capacity Guide:**
| Capacity | Runtime | Recharge Freq |
|----------|---------|---------------|
| 1000mAh | 2-3 days | Every 2 days |
| 2000mAh | 4-6 days | Weekly |
| 3000mAh | 1 week | Weekly |

**Runtime Calculation:**
```
Active: 150mA (WiFi on)
Sleep: 50mA (WiFi periodic)
Average: ~75mA

2000mAh ÷ 75mA ≈ 26 hours continuous
With sleep mode: 4-6 days typical
```

**Pros:**
- ✅ Compact
- ✅ Clean look
- ✅ Truly portable
- ✅ Built-in charging

**Cons:**
- ❌ More complex wiring
- ❌ Battery safety considerations
- ❌ Need to monitor charge level

**Safety Notes:**
- ⚠️ Use protected LiPo batteries
- ⚠️ Don't over-discharge (< 3.0V)
- ⚠️ Use proper charger module
- ⚠️ Don't puncture or overheat

**Best For:** Wall-mounted, cordless operation

---

### Option 4: Solar Power (Experimental)

**Components:**
- 6V solar panel (2W+)
- LiPo battery
- Solar charge controller
- Boost converter (if needed)

**Feasibility:**
- E-ink very power-efficient
- Possible for outdoor installations
- Needs direct sunlight
- More complex setup

---

## Wiring Diagrams

### Basic Breadboard Layout

```
                                E-Ink Display
                                ┌───────────┐
ESP32 DevKit                    │           │
┌──────────────┐               │  2.9"     │
│              │               │  E-Paper  │
│         3.3V ├───────────────┤ VCC       │
│          GND ├────┬──────────┤ GND       │
│              │    │          │           │
│       GPIO23 ├────┼──────────┤ DIN       │
│       GPIO18 ├────┼──────────┤ CLK       │
│        GPIO5 ├────┼──────────┤ CS        │
│       GPIO17 ├────┼──────────┤ DC        │
│       GPIO16 ├────┼──────────┤ RST       │
│        GPIO4 ├────┼──────────┤ BUSY      │
│              │    │          └───────────┘
│       GPIO32 ├────┼──[BTN1]──┐
│       GPIO33 ├────┼──[BTN2]──┤
│       GPIO25 ├────┼──[BTN3]──┼──GND
│       GPIO26 ├────┼──[BTN4]──┤
│       GPIO27 ├────┴──[BTN5]──┘
│              │
│         5V   ├─── To USB Power
│          GND ├─── 
└──────────────┘
```

### Detailed Button Wiring

```
ESP32 GPIO Pin        Button         GND Rail
      32   ───────────[ ]─────────────●
      33   ───────────[ ]─────────────●
      25   ───────────[ ]─────────────●
      26   ───────────[ ]─────────────●
      27   ───────────[ ]─────────────●

Note: Internal pull-up resistors enabled in firmware
No external resistors needed
```

### SPI Connection Details

```
ESP32 SPI Pins:
┌──────────────────────────────────┐
│  GPIO23 → MOSI (Master Out)      │
│  GPIO18 → SCK (Clock)            │
│  GPIO19 → MISO (not used here)   │
│  GPIO5  → CS (Chip Select)       │
└──────────────────────────────────┘

E-Ink Control Pins:
┌──────────────────────────────────┐
│  GPIO17 → DC (Data/Command)      │
│  GPIO16 → RST (Reset)            │
│  GPIO4  → BUSY (Status Input)    │
└──────────────────────────────────┘
```

### Power Distribution

```
USB Power (5V)
     ↓
  ESP32 VIN
     ↓
  [Built-in Regulator]
     ↓
   3.3V Output
     ├──→ E-Ink Display VCC
     └──→ Button Pull-ups (internal)
```

---

## Enclosure Ideas

### Option 1: 3D Printed Case

**Design Considerations:**
- Button access holes or extended buttons
- Display window (clear acrylic)
- USB port access
- Ventilation slots
- Wall mount points or stand

**Resources:**
- Thingiverse, Printables for designs
- OpenSCAD for custom models
- Local maker space for printing

**Estimated Cost:** $5-15 (if printing yourself)

---

### Option 2: Project Box

**Recommended Sizes:**
- 100x68x50mm (compact)
- 120x80x40mm (comfortable)
- 150x100x50mm (spacious)

**Modifications Needed:**
- Drill holes for buttons
- Cut window for display
- USB cable port

**Materials:**
- ABS plastic (common)
- Aluminum (premium look)
- Wood (DIY aesthetic)

**Estimated Cost:** $5-15

---

### Option 3: Picture Frame

**Perfect for wall-mount aesthetic!**

**Materials:**
- 4x6" or 5x7" picture frame
- Remove glass/backing
- Mount display facing out
- ESP32 hidden behind
- Buttons on side or bottom

**Pros:**
- ✅ Clean, decorative look
- ✅ Matches home decor
- ✅ Easy wall mounting

**Estimated Cost:** $8-20

---

### Option 4: Custom Wooden Box

**For the DIY enthusiast:**

**Materials:**
- Thin plywood or MDF
- Wood glue
- Stain/paint
- Clear acrylic for display window

**Tools Needed:**
- Saw
- Drill
- Sandpaper

**Estimated Cost:** $10-25

---

## Cost Analysis

### Single Device Budget

**Minimum (Breadboard Build):**
```
ESP32 Board:        $6
E-Ink Display:      $15
Buttons (5):        $3
Jumper Wires:       $3
USB Cable:          $3
Breadboard:         $3
─────────────────────
TOTAL:              $33
```

**Comfortable (With Enclosure):**
```
ESP32 Board:        $10
E-Ink Display:      $20
Buttons (better):   $5
Wires & Supplies:   $5
USB Cable:          $5
Enclosure:          $10
─────────────────────
TOTAL:              $55
```

**Premium (Battery Powered):**
```
ESP32 Board:        $10
E-Ink Display:      $25
Buttons (premium):  $8
LiPo Battery:       $10
TP4056 Charger:     $3
Custom Enclosure:   $15
Wire & Supplies:    $8
─────────────────────
TOTAL:              $79
```

### Two-Device System

**Mom + Dad Basic Setup:**
- 2x Minimum builds: $66
- Server: Raspberry Pi Zero W ($15) or existing computer ($0)
- **Total: $66-81**

**Family System (4 Devices):**
- 4x Comfortable builds: $220
- Raspberry Pi 4 server: $45
- **Total: $265**

---

### Cost Savings Tips

1. **Buy in bulk** - 5+ ESP32 boards ~$5 each
2. **AliExpress** - 2-4 week shipping saves 40-50%
3. **Reuse parts** - USB cables, power adapters
4. **Skip enclosure** - Start with breadboard
5. **Group purchase** - Split shipping with friends
6. **Wait for sales** - Amazon Prime Day, Black Friday

---

## Alternative Components

### Budget ESP32 Options

| Board | Price | Notes |
|-------|-------|-------|
| ESP32 DevKitC | $8-10 | Standard, reliable |
| WEMOS D32 | $6-8 | Compact, good |
| DOIT ESP32 | $5-7 | Cheaper, basic |
| Avoid: Generic clones | $3-5 | Quality issues |

### Display Alternatives

**If 2.9" unavailable:**
- 2.13" - Works with minor code changes
- 4.2" - Better readability, more expensive
- 1.54" - Too small, not recommended

**Other Brands:**
- Good Display (GDEW029)
- Pervasive Displays
- DKE (Dalian Good Display)

---

## Shopping Checklist

Print this when ordering parts:

### Essential (Per Device)
- [ ] ESP32 development board (x1)
- [ ] Waveshare 2.9" e-ink display (x1)
- [ ] Push buttons 12x12mm (x5)
- [ ] Female-to-female jumper wires (x20)
- [ ] Micro USB cable (x1)
- [ ] Breadboard 400+ points (x1)

### Optional
- [ ] USB power adapter 5V 1A
- [ ] Project enclosure
- [ ] LiPo battery & charger
- [ ] Slide switch
- [ ] Perfboard for permanent build
- [ ] Heat shrink tubing

### Tools (If You Don't Have)
- [ ] Soldering iron & solder
- [ ] Wire strippers
- [ ] Multimeter
- [ ] Small screwdrivers
- [ ] Flush cutters

---

## Quality Check on Arrival

When parts arrive, test before assembling:

### ESP32 Testing
1. Connect to computer via USB
2. Power LED should light
3. Check Device Manager (Windows) or dmesg (Linux)
4. Upload blink sketch to verify programming

### Display Testing
1. Check for physical damage
2. Verify ribbon cable connector intact
3. Test with example sketch before final assembly

### Button Testing
1. Use multimeter in continuity mode
2. Should show continuity only when pressed
3. All 4 pins should work in pairs

---

**Next Steps:** Proceed to [ASSEMBLY.md](ASSEMBLY.md) for detailed build instructions.
