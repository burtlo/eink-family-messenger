# E-Ink Family Messenger

A simple, heartfelt communication device for families using ESP32 and e-ink displays. Send predefined messages to loved ones with the press of a button.

![Project Status](https://img.shields.io/badge/status-ready%20to%20build-success)
![Hardware](https://img.shields.io/badge/hardware-ESP32-blue)
![Display](https://img.shields.io/badge/display-e--ink%202.9%22-green)
![Cost](https://img.shields.io/badge/cost-%2433--79%20per%20device-orange)

---

## ✨ What Is This?

The E-Ink Family Messenger is a dedicated communication device that lets family members send simple, meaningful messages to each other with the press of a button. No smartphones, no apps, no distractions—just pure, intentional connection.

**Perfect for:**
- 👴 Elderly parents who want to stay connected
- 👨‍👩‍👧‍👦 Families spread across different rooms or homes
- 💑 Couples who want quick "thinking of you" messages
- 🌍 Long-distance relationships
- 👶 Kids learning to communicate (safe, parent-controlled)

---

## 🎯 Features

- ✅ **5 Customizable Buttons** - Pre-program meaningful messages
- ✅ **E-Ink Display** - Easy to read, no eye strain, ultra-low power
- ✅ **WiFi Connected** - Works anywhere in your home network
- ✅ **Simple Web Interface** - Manage devices and send test messages
- ✅ **Multi-Device Support** - Connect unlimited family members
- ✅ **Open Source** - Fully customizable hardware and software
- ✅ **Low Cost** - $33-79 per device depending on options
- ✅ **Easy to Build** - No advanced skills required

---

## 🚀 Quick Start

**Total Time:** 2-4 hours for your first device

1. **Order Parts** ($33-55) - ESP32, e-ink display, buttons, wires
2. **Setup Software** (30 min) - Arduino IDE, Node.js server
3. **Assemble Hardware** (45 min) - Breadboard connections
4. **Configure & Upload** (30 min) - WiFi settings, firmware
5. **Test & Use** (15 min) - Send your first message!

**👉 Start here:** [QUICKSTART.md](docs/QUICKSTART.md)

---

## 📸 What It Looks Like

### Hardware Assembly
```
┌─────────────────────────────────┐
│        E-Ink Display            │
│    ┌──────────────────┐         │
│    │                  │         │
│    │   [Message]      │         │
│    │   [Emoji] 💕     │         │
│    │                  │         │
│    └──────────────────┘         │
│                                 │
│  [❤️]  [💭]  [🏠]  [📞]  [🌙] │  ← Buttons
└─────────────────────────────────┘
```

### Example Messages
- **Button 1:** "I love you! ❤️"
- **Button 2:** "Thinking of you 💭"
- **Button 3:** "On my way home 🏠"
- **Button 4:** "Call me when free 📞"
- **Button 5:** "Good night! 😴"

*Fully customizable to your family's needs!*

---

## 📦 What's Included

### Firmware (ESP32 Arduino Code)
- Complete WiFi and e-ink display control
- 5-button handler with debouncing
- HTTP client for server communication
- Status indicators and error handling
- **Location:** [`firmware/`](firmware/)

### Backend Server (Node.js)
- REST API for device management
- Message routing and pairing
- Beautiful web control panel
- Device status monitoring
- **Location:** [`backend/`](backend/)

### Complete Documentation
- **[QUICKSTART.md](docs/QUICKSTART.md)** - Get started in 5 steps
- **[HARDWARE.md](docs/HARDWARE.md)** - Component details and wiring
- **[SHOPPING.md](docs/SHOPPING.md)** - Where to buy everything
- **[ASSEMBLY.md](docs/ASSEMBLY.md)** - Step-by-step build guide
- **[USAGE.md](docs/USAGE.md)** - Daily operation and tips
- **[BUILD_CHECKLIST.md](BUILD_CHECKLIST.md)** - Track your progress

---

## 🛠️ Bill of Materials

### Essential Components (Per Device)

| Component | Est. Cost | Where to Buy |
|-----------|-----------|--------------|
| ESP32 Dev Board | $6-10 | Amazon, AliExpress |
| Waveshare 2.9" E-Ink | $15-25 | Amazon, Waveshare |
| Push Buttons (5x) | $3-5 | Amazon, local store |
| Jumper Wires | $3-5 | Amazon, AliExpress |
| USB Cable | $3-5 | Amazon, existing |
| Breadboard | $3-5 | Amazon, local store |
| **Total** | **$33-55** | |

### Optional Upgrades
- LiPo Battery + Charger ($10-15) - Wireless operation
- Project Enclosure ($5-15) - Clean finish
- Perfboard ($3-8) - Permanent assembly

**👉 Full details:** [HARDWARE.md](docs/HARDWARE.md) | [SHOPPING.md](docs/SHOPPING.md)

---

## 💻 Software Requirements

### For Device Firmware
- **Arduino IDE** (1.8.19+ or 2.x)
- **ESP32 Board Support** (via Board Manager)
- **Libraries:** GxEPD2, Adafruit GFX, ArduinoJson

### For Backend Server
- **Node.js** (v14.0.0+)
- **npm** packages: express, cors

**👉 Installation guide:** [firmware/README.md](firmware/README.md) | [backend/README.md](backend/README.md)

---

## 📋 Build Process Overview

```mermaid
graph LR
    A[Order Parts] --> B[Setup Software]
    B --> C[Assemble Hardware]
    C --> D[Configure Firmware]
    D --> E[Test Everything]
    E --> F[Build Enclosure]
    F --> G[Deploy & Enjoy!]
```

**Detailed checklist:** [BUILD_CHECKLIST.md](BUILD_CHECKLIST.md)

---

## 🌐 System Architecture

```
┌─────────────┐      WiFi       ┌──────────────┐      WiFi       ┌─────────────┐
│   Device 1  │◄────────────────►│ Node.js      │◄────────────────►│   Device 2  │
│   (Mom)     │    HTTP API     │ Server       │    HTTP API     │   (Dad)     │
│   ESP32     │                 │ Port 3000    │                 │   ESP32     │
│   E-Ink     │                 │              │                 │   E-Ink     │
└─────────────┘                 │ Web Dashboard│                 └─────────────┘
                                │ Message Queue│
                                │ Device Pairing│
                                └──────────────┘
                                       ▲
                                       │ HTTP
                                       ▼
                                ┌──────────────┐
                                │  Web Browser │
                                │  Control     │
                                │  Panel       │
                                └──────────────┘
```

**Key Features:**
- Devices check server every 5 seconds for new messages
- Server routes messages between paired devices
- Web interface for management and testing
- Works entirely on local network (no internet required)

---

## 🎨 Customization Ideas

### Button Messages
- **For Elderly:** "I'm okay" ✅, "Need help" 🆘, "Good morning" ☀️
- **For Kids:** "Love you Mom!" ❤️, "Homework done!" 📚, "Can I have a snack?" 🍪
- **For Couples:** Inside jokes, daily affirmations, appointment reminders
- **For Roommates:** "Taking out trash" 🗑️, "Pizza tonight?" 🍕, "Cleaned kitchen" ✨

### Hardware Variations
- Larger 4.2" or 7.5" displays for easier reading
- Arcade-style buttons for more tactile feedback
- Battery-powered for true wireless operation
- Custom 3D-printed or wooden enclosures
- Wall-mount picture frame style

### Software Enhancements
- Add sound/beep when message received
- Implement sleep mode for power saving
- Add more than 5 buttons
- Create custom message schedules
- Integrate with home automation

---

## 🤝 Use Cases

### Long-Distance Grandparents
> "My grandma loves getting messages from us. She's not comfortable with smartphones, but this is perfect. She just presses a button and we know she's thinking of us!"

**Setup:** One device at grandma's house, paired with family devices

---

### Work-From-Home Families
> "My wife and I both work from home. Instead of interrupting each other, we send quick messages. 'Coffee break?' or 'Free for lunch?' It's so much better than texts."

**Setup:** One device per office, paired together

---

### Elderly Care
> "Dad lives alone. Each morning he presses the 'I'm okay' button. If we don't receive it by 10am, we know to check in. It gives us peace of mind."

**Setup:** Device at parent's home with safety check-ins

---

### Multi-Generational Families
> "We have 5 devices: one for each kid's room, one in our bedroom, and one at grandma's. The kids love sending goodnight messages to grandma."

**Setup:** Network of devices all paired together

---

## 📖 Documentation

| Document | Description | Audience |
|----------|-------------|----------|
| [QUICKSTART.md](docs/QUICKSTART.md) | 5-step setup guide | Everyone starting out |
| [HARDWARE.md](docs/HARDWARE.md) | Component specs, wiring diagrams | Hardware builders |
| [SHOPPING.md](docs/SHOPPING.md) | Where to buy, price comparison | First-time buyers |
| [ASSEMBLY.md](docs/ASSEMBLY.md) | Step-by-step build instructions | Hands-on builders |
| [USAGE.md](docs/USAGE.md) | Daily operation, troubleshooting | End users, families |
| [firmware/README.md](firmware/README.md) | Arduino setup, code reference | Developers |
| [backend/README.md](backend/README.md) | Server deployment, API docs | System admins |
| [BUILD_CHECKLIST.md](BUILD_CHECKLIST.md) | Phase-by-phase progress tracker | Project managers |

---

## 🐛 Troubleshooting

### Quick Fixes

**Device won't connect to WiFi?**
- Check SSID/password (case-sensitive!)
- Verify 2.4GHz network (ESP32 doesn't support 5GHz)
- Move closer to router

**Display shows nothing?**
- Verify all 8 connections
- Check using 3.3V (not 5V!)
- Try GxEPD2 example sketches first

**Messages not sending?**
- Check devices are paired in web interface
- Verify server is running
- Check firewall isn't blocking port 3000

**👉 Full troubleshooting guides in each README**

---

## 🙋 FAQ

**Q: Do I need coding experience?**  
A: No! Follow the guides step-by-step. Copy/paste configuration, upload firmware, done.

**Q: How much does it cost?**  
A: $33-79 per device depending on options. 2-device family setup: ~$65-110.

**Q: How hard is it to build?**  
A: First device: 2-4 hours. No soldering required for breadboard build. Second device: 1 hour.

**Q: Can it work without internet?**  
A: Yes! Works entirely on local network. Server can run on Raspberry Pi or spare computer.

**Q: What if I don't have a 3D printer?**  
A: Not required! Works great on breadboard, or use a simple project box from Amazon.

**Q: Can I use it for elderly parents?**  
A: Absolutely! That's one of the best use cases. Large buttons, simple operation, no smartphone needed.

**Q: How long does the battery last?**  
A: With 2000mAh LiPo: 4-6 days typical use. USB power is simpler for stationary installations.

**👉 More questions answered in [USAGE.md](docs/USAGE.md)**

---

## 🤝 Contributing

This is an open-source project! Contributions welcome:

- 🐛 **Report bugs** via GitHub Issues
- 💡 **Suggest features** or improvements
- 📝 **Improve documentation** 
- 🔧 **Submit pull requests** with enhancements
- 📸 **Share your builds** and inspire others
- ⭐ **Star this repo** if you find it useful!

---

## 📜 License

This project is released under the **MIT License**.

You are free to:
- ✅ Use commercially
- ✅ Modify
- ✅ Distribute
- ✅ Private use

**Just give credit and don't hold us liable!**

---

## 🙏 Credits

**Inspired by:**
- The desire to help families stay connected in meaningful ways
- Elderly parents who struggle with smartphone interfaces
- The beauty and simplicity of e-ink technology
- Open-source community contributions

**Built with:**
- [ESP32](https://www.espressif.com/en/products/socs/esp32) by Espressif
- [GxEPD2](https://github.com/ZinggJM/GxEPD2) by Jean-Marc Zingg
- [Waveshare E-Paper](https://www.waveshare.com/product/displays/e-paper.htm) displays
- [Arduino](https://www.arduino.cc/) ecosystem
- [Node.js](https://nodejs.org/) and [Express](https://expressjs.com/)

---

## 🌟 Show Your Support

If you find this project useful:

- ⭐ **Star this repository**
- 📣 **Share with friends and family**
- 📸 **Post your build photos**
- 💝 **Tell your success stories**
- 🐛 **Report issues to improve it**

**Let's help families stay connected!** ❤️

---

## 📞 Get Help

### Support Options
1. **Read the docs** - 90% of questions answered in guides
2. **GitHub Issues** - Report bugs or ask questions
3. **Arduino Forums** - General ESP32/Arduino help
4. **Community** - Share builds and learn from others

### Before Asking for Help
- ✅ Read relevant documentation
- ✅ Check troubleshooting sections
- ✅ Include Serial Monitor output
- ✅ Describe what you've tried
- ✅ Include hardware details

**We're here to help make this work for your family!**

---

## 🗺️ Roadmap

**Current Version: 1.0.0**

**Planned Features:**
- [ ] Mobile app for message sending
- [ ] Deep sleep mode for extended battery life
- [ ] Photo/simple drawing support
- [ ] Multi-language support
- [ ] Cloud server option (optional)
- [ ] Scheduled messages
- [ ] Message history/archive
- [ ] Voice message recording (advanced)

**Vote for features in GitHub Issues!**

---

## ❤️ Final Words

This project is about more than just electronics—it's about helping people connect in genuine, meaningful ways.

Whether you're building this for elderly parents, your own family, or a friend in need, thank you for taking the time to create something that brings people closer together.

**Happy building, and may your messages always bring smiles!** 😊

---

**Project Status:** ✅ Ready to Build  
**Last Updated:** 2026-08-15  
**Maintainer:** Open Source Community

---

<div align="center">

**[📖 Read the Docs](docs/QUICKSTART.md)** | **[🛒 Shopping Guide](docs/SHOPPING.md)** | **[🔧 Build Guide](docs/ASSEMBLY.md)** | **[💬 Get Help](https://github.com/yourusername/eink-family-messenger/issues)**

Made with ❤️ for families everywhere

</div>
