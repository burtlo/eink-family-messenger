# E-Ink Family Messenger - Usage Guide

Complete guide for daily operation, maintenance, and getting the most out of your family messenger system.

## Table of Contents

- [Daily Operation](#daily-operation)
- [Understanding the Display](#understanding-the-display)
- [Sending Messages](#sending-messages)
- [Managing Devices](#managing-devices)
- [Troubleshooting](#troubleshooting)
- [Maintenance](#maintenance)
- [Family Tips](#family-tips)
- [FAQ](#faq)

---

## Daily Operation

### Powering On

**First Power-Up:**
1. Connect USB power
2. Device displays "E-Ink Messenger Starting up..."
3. Wait for "Ready! Press any button"
4. Takes 10-15 seconds

**Subsequent Power-Ups:**
- Automatic on USB connection
- Reconnects to WiFi (~5 seconds)
- Checks for pending messages
- Ready to use immediately

### Normal Operation

**Device is always:**
- ✅ Listening for incoming messages
- ✅ Monitoring button presses
- ✅ Maintaining WiFi connection
- ✅ Checking server every 5 seconds

**What you'll see:**
- Messages appear automatically when received
- Status indicators in corner
- Battery level (if battery-powered)

### Powering Off

**Safe Shutdown:**
1. Simply disconnect USB power
2. Or turn off power switch (if installed)
3. No special procedure needed

**Note:** Messages received while off will be waiting when powered back on.

---

## Understanding the Display

### Status Indicators

**Corner Symbols:**
```
┌────────────────────┐
│ W S            8/12│  ← Message count
│                    │
│    YOUR MESSAGE    │
│       HERE         │
│                    │
└────────────────────┘
  ↑ ↑
  │ └─ Server connected
  └─── WiFi connected
```

**What They Mean:**
- **W** - WiFi connected to router
- **S** - Server reachable and responding
- **Numbers** - Messages sent/received count
- **No symbols** - Connection issue (see troubleshooting)

### Message Display

**When Message Received:**
1. Display clears
2. Emoji appears (large, top)
3. Message text below
4. Displays for 10 seconds (configurable)
5. Automatically checks for next message

**Example Display:**
```
┌────────────────────┐
│                    │
│        ❤️          │
│                    │
│   I love you!      │
│   Miss you so      │
│   much today       │
│                    │
└────────────────────┘
```

### Display States

| State | What It Means |
|-------|---------------|
| "Ready! Press any button" | Idle, waiting for action |
| "Sending..." | Button pressed, message going out |
| "Sent! [message]" | Confirmation of successful send |
| "Connecting..." | Starting WiFi connection |
| "No WiFi" | Can't connect to network |
| Emoji + Message | Received message displaying |

---

## Sending Messages

### Using Physical Buttons

**Basic Process:**
1. Press any button
2. Display shows "Sending..." with your message
3. Wait 1-2 seconds
4. Shows "Sent!" confirmation
5. Returns to ready state

**Button Functions (Default):**
```
┌─────────────────────────────────────┐
│  Button 1:  I love you! ❤️           │
│  Button 2:  Thinking of you 💭       │
│  Button 3:  On my way home 🏠        │
│  Button 4:  Call me when free 📞     │
│  Button 5:  Good night! 😴           │
└─────────────────────────────────────┘
```

**Button Response:**
- Press duration: Quick press (< 1 second)
- Debounce: Won't register multiple presses
- Feedback: Immediate visual confirmation

### Using Web Interface

**Sending from Dashboard:**
1. Open http://YOUR_SERVER_IP:3000
2. Click "Send Message" tab
3. Select "From Device" dropdown
4. Choose or type emoji
5. Enter message text
6. Click "Send Message"

**When to Use:**
- Testing device reception
- Sending custom messages
- Remote message sending
- Monitoring system health

### Message Delivery

**Timing:**
- **Sent:** Immediate (< 1 second)
- **Received:** Within 5 seconds (configurable)
- **Displayed:** 10 seconds per message

**Multiple Recipients:**
- One button press sends to all paired devices
- Each device receives independently
- No confirmation of delivery to end devices

**Message Queue:**
- Up to 10 messages queued
- Oldest displayed first
- Automatic cleanup after 24 hours

---

## Managing Devices

### Web Interface Overview

**Dashboard URL:** http://YOUR_SERVER_IP:3000

**Main Tabs:**

1. **Devices** - View all registered devices
2. **Pair Devices** - Create/manage pairings
3. **Send Message** - Test message sending
4. **API Docs** - Technical reference

### Viewing Device Status

**Devices Tab Shows:**
- Device name and ID
- Online/offline status
- Last seen timestamp
- Messages sent/received count

**Status Colors:**
- 🟢 Green = Online (< 2 min since last contact)
- 🔴 Red = Offline (> 2 min no contact)

### Pairing Devices

**Creating a Pairing:**
1. Go to "Pair Devices" tab
2. Select first device from dropdown
3. Select second device from dropdown
4. Click "Create Pairing"
5. Verify pairing appears in list

**Pairing Rules:**
- Each device can pair with multiple others
- Pairings are bidirectional
- Messages sent to all paired devices

**Example Pairings:**
```
Mom's Device  ←→  Dad's Device
Mom's Device  ←→  Kitchen Display
Dad's Device  ←→  Garage Display
Kids' Device  ←→  Parents' Device
```

### Unpairing Devices

1. Find pairing in "Active Pairings" list
2. Click "Unpair" button
3. Confirm action
4. Messages will no longer route between them

---

## Troubleshooting

### Common Issues & Solutions

#### "No WiFi" Displayed

**Causes:**
- Router turned off
- WiFi password changed
- Signal too weak
- ISP outage

**Solutions:**
1. Check router is on
2. Move device closer to router
3. Verify other devices can connect
4. Check WiFi credentials in config
5. Restart device (unplug/replug)

**Device Will:**
- Automatically retry connection every 30 seconds
- Continue working once WiFi restored

---

#### Messages Not Sending

**Check:**
1. WiFi connected? (W symbol present)
2. Server connected? (S symbol present)
3. Devices paired? (check web interface)
4. Server running? (access dashboard)

**Test:**
1. Send message from web interface → If this works, button issue
2. Check serial monitor for error messages
3. Verify pairing exists

**Quick Fix:**
- Restart device
- Check server is running
- Verify pairing in web interface

---

#### Messages Not Receiving

**Possible Causes:**
- Device offline
- Not checking server (firmware issue)
- Message queue full
- Not paired with sender

**Debugging:**
1. Check device online in dashboard
2. Look at "Last Seen" timestamp
3. Send test message from web interface
4. Check Serial Monitor output

**Solutions:**
- Restart receiving device
- Verify pairing
- Clear message queue (automatic after 24h)
- Check MESSAGE_CHECK_INTERVAL in config

---

#### Display Not Updating

**Symptoms:**
- Stuck on one message
- Blank screen
- Garbled display

**Solutions:**
1. **Soft Reset:** Press ESP32 reset button
2. **Power Cycle:** Unplug and replug USB
3. **Check Connections:** Verify display wires secure
4. **Re-upload Firmware:** May fix software issues

**Display Characteristics:**
- Takes 2-4 seconds to refresh (normal)
- May show "ghost" images briefly (normal)
- Partial refresh may flicker (normal)

---

#### Button Not Working

**Test Button:**
1. Open Serial Monitor (115200 baud)
2. Press button
3. Should see "Button X pressed" message

**If No Response:**
1. Check button wire connections
2. Verify GPIO pin in config.h
3. Test button with multimeter
4. Try different button

**If Multiple Triggers:**
- Increase DEBOUNCE_DELAY in config.h
- Check for button bouncing
- Replace poor-quality button

---

#### Server Unreachable

**Symptoms:**
- No S indicator
- "Registration failed" in Serial Monitor
- Messages don't send

**Check Server:**
```bash
# On server computer:
curl http://localhost:3000/api/health

# Expected:
{"status":"ok", ...}
```

**Common Fixes:**
1. Restart server: `node server.js`
2. Check firewall: Allow port 3000
3. Verify SERVER_URL in config.h
4. Ensure same network as devices

---

### Advanced Troubleshooting

#### Serial Monitor Debugging

**Enable Debug Mode:**
- Uncomment `#define DEBUG_MODE` in config.h
- Re-upload firmware
- Open Serial Monitor (115200 baud)

**Useful Information:**
- WiFi connection status
- HTTP response codes
- Message send/receive logs
- Error messages

**Common Error Codes:**
- `HTTP 200` - Success
- `HTTP 404` - Endpoint not found
- `HTTP 500` - Server error
- `HTTP -1` - Timeout (can't reach server)

#### Reset to Factory

**If All Else Fails:**
1. Re-download firmware
2. Create fresh config.h from example
3. Upload to device
4. Re-register in web interface
5. Re-create pairings

**This Clears:**
- WiFi settings
- Device configuration
- Message queue (server-side)

---

## Maintenance

### Daily

**No maintenance required!**
- Device operates autonomously
- Messages auto-delete after 24h
- WiFi auto-reconnects

### Weekly

**Optional Checks:**
1. Verify all devices online
2. Check message count statistics
3. Clean display (soft cloth)
4. Verify pairings intact

### Monthly

**Recommended:**
1. Restart all devices (power cycle)
2. Check server logs
3. Update firmware if available
4. Verify battery charge (if applicable)

### Physical Maintenance

**Display Care:**
- Wipe gently with microfiber cloth
- Don't use cleaning chemicals
- Avoid direct sunlight (fading)
- Keep dry (not waterproof)

**Button Care:**
- Clean with dry cloth
- Don't press too hard
- Replace if stuck or unresponsive

**Connections:**
- Check wires monthly (if breadboard)
- Look for loose connections
- Verify USB cable secure

---

## Family Tips

### Getting Started with Family

**Week 1: Introduction**
- Demonstrate how to send messages
- Press each button together
- Explain what each button does
- Show how messages appear on other device

**Week 2: Habit Building**
- Encourage morning greetings
- "Good night" messages before bed
- "Thinking of you" randomly
- Celebrate usage!

**Week 3: Natural Use**
- Let family use naturally
- Don't force interactions
- Observe patterns
- Adjust messages if needed

### Message Frequency

**Good Balance:**
- 2-5 messages per day
- Morning greeting
- Evening check-in
- Random "thinking of you"

**Avoid:**
- Overwhelming with messages
- Feeling obligated to respond
- Using as primary communication

**Remember:** This complements, not replaces, other communication!

### For Elderly Users

**Setup Tips:**
- Large buttons (12x12mm minimum)
- Simple 3 buttons instead of 5
- Clear labels on buttons
- Place in routine location (kitchen table)

**Message Examples:**
- "Good morning!" ☀️
- "I'm okay" ✅
- "Call me" 📞

**Teaching:**
- Practice together multiple times
- Leave written instructions
- Call to remind initially
- Be patient!

### For Kids

**Age-Appropriate:**
- Colorful buttons
- Simple emojis (🎉 ⭐ 💖)
- Short messages
- Fun interaction

**Message Ideas:**
- "Love you!" ❤️
- "Great job!" 👍
- "Homework done!" ✅
- "Come play!" 🎮

**Educational:**
- Teaches technology responsibly
- Practices reading
- Builds family connection
- Safe, monitored communication

### For Couples

**Staying Connected:**
- "Miss you" during work day
- "On my way home" commute notice
- "Love you" random affirmations
- Inside jokes via custom messages

**Long Distance:**
- Time zone consideration
- Daily check-ins
- "Thinking of you" prompts
- Countdown to reunion

### Multi-Device Networks

**Example Setups:**

**Nuclear Family:**
```
Mom ←→ Dad
Mom ←→ Kids
Dad ←→ Kids
Kitchen Display ←→ All
```

**Extended Family:**
```
Grandma ←→ All Adult Kids
Each Adult ←→ Their Kids
Cousins ←→ Cousins
```

**Roommates:**
```
All ←→ All (group chat style)
Shared spaces ←→ Everyone
```

---

## FAQ

### General Questions

**Q: Can I send messages longer than a few words?**
A: Display is 296x128 pixels. Fits ~15-20 words comfortably. Longer messages auto-wrap but may be truncated.

**Q: Can I send pictures?**
A: Not with default firmware. E-ink displays are limited. Could be added with custom code.

**Q: How many messages can be queued?**
A: 10 messages maximum per device. Oldest display first. Auto-delete after 24 hours.

**Q: Can I customize button messages?**
A: Yes! Edit config.h and re-upload firmware. Change text and emoji for each button.

**Q: How much does it cost to operate?**
A: Practically nothing. ~1-2W power consumption. Server uses minimal resources.

---

### Technical Questions

**Q: What WiFi does it support?**
A: 2.4GHz 802.11 b/g/n only. Does NOT support 5GHz networks.

**Q: Can I use without internet?**
A: Yes! Works entirely on local network. Server can run on local computer or Raspberry Pi.

**Q: What's the range?**
A: Limited by WiFi range. Typically 30-100 feet from router depending on walls/obstacles.

**Q: Can I access remotely?**
A: Yes, if server is exposed to internet (requires port forwarding or VPS). Not recommended unless you understand security.

**Q: Is it secure?**
A: Basic implementation has no encryption. Fine for home network. Add HTTPS/authentication for internet exposure.

**Q: What if power goes out?**
A: Device reboots when power restored. Reconnects automatically. Messages sent during outage are lost.

---

### Customization Questions

**Q: Can I add more than 5 buttons?**
A: Yes! ESP32 has many GPIO pins. Modify config.h and increase NUM_BUTTONS.

**Q: Can I use different sized display?**
A: Yes! Other Waveshare sizes work. May need minor code changes for different resolution.

**Q: Can I make it battery-powered?**
A: Yes! Use LiPo battery + TP4056 charger. Typical runtime: 3-7 days depending on capacity and usage.

**Q: Can I change how often it checks for messages?**
A: Yes! Edit MESSAGE_CHECK_INTERVAL in config.h. Default: 5000ms (5 seconds).

**Q: Can I add a beep/sound when message received?**
A: Yes! Add piezo buzzer and code to play sound. GPIO pin + simple tone code.

---

### Troubleshooting Questions

**Q: Display stays blank after power-on?**
A: Check all 8 display connections. Verify 3.3V power (not 5V!). Try GxEPD2 example sketch.

**Q: Gets WiFi but not server connection?**
A: Verify SERVER_URL in config. Check firewall. Ensure server is running. Try pinging server from another device.

**Q: Messages delayed or not arriving?**
A: Check device is online in dashboard. Verify pairing exists. Check MESSAGE_CHECK_INTERVAL. Restart device.

**Q: Random reboots or crashes?**
A: Usually power issue. Use quality power supply (1A minimum). Check USB cable. Add capacitor on power.

**Q: How do I factory reset?**
A: Re-upload firmware. Use web interface to delete device. Re-register and re-pair.

---

## Best Practices

### Placement

**Good Locations:**
- Kitchen counter (high traffic)
- Bedside table (morning/night messages)
- Home office desk (work-from-home check-ins)
- Entryway table (leaving/arriving notices)

**Avoid:**
- Direct sunlight (screen fading)
- Humid areas (electronics risk)
- Out of WiFi range
- Where kids might grab/pull

### Usage Patterns

**Successful Users Report:**
- Morning greeting ritual
- Commute notifications
- Random "thinking of you" messages
- Goodnight messages
- Total: 3-5 messages/day

**Less Successful:**
- Sending too frequently (loses meaning)
- Using only for urgent matters
- Forgetting to power on device
- Not teaching family how to use

### Creating Habits

**Build Routine:**
1. Place in consistent location
2. Use at regular times
3. Keep messages positive
4. Don't force usage
5. Celebrate interactions!

---

## Getting Help

### Information to Gather

**Before Asking for Help:**
1. Serial Monitor output (full boot sequence)
2. Web dashboard screenshot
3. Description of issue
4. What you've tried
5. Hardware setup details

### Support Resources

**Documentation:**
- [QUICKSTART.md](QUICKSTART.md) - Initial setup
- [HARDWARE.md](HARDWARE.md) - Component details
- [ASSEMBLY.md](ASSEMBLY.md) - Building guide
- [firmware/README.md](../firmware/README.md) - Code reference
- [backend/README.md](../backend/README.md) - Server setup

**Community:**
- GitHub Issues - Bug reports and questions
- Arduino Forums - General Arduino/ESP32 help
- r/esp32 - Reddit community

---

## Conclusion

The E-Ink Family Messenger is designed to be simple, reliable, and meaningful. With proper setup and care, it provides years of family connection.

**Remember:**
- Keep messages positive
- Use regularly but don't overdo
- Maintain devices monthly
- Have fun with it!

**Enjoy staying connected with your loved ones!** ❤️

---

*Last Updated: 2026-08-15*
