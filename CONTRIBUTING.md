# Contributing to E-Ink Family Messenger

Thank you for your interest in contributing! This project is designed to help families stay connected, and your contributions can help make that happen for even more people.

## Ways to Contribute

### 🐛 Report Bugs

Found a bug? Help us fix it!

**Before submitting:**
- Check if the issue already exists
- Try the troubleshooting steps in relevant README files
- Gather details (see below)

**Submit via GitHub Issues with:**
- Clear title describing the issue
- Steps to reproduce
- Expected vs actual behavior
- Hardware details (ESP32 model, display type)
- Software versions (Arduino IDE, libraries)
- Serial Monitor output (if applicable)
- Photos of setup (if hardware-related)

### 💡 Suggest Features

Have an idea? We'd love to hear it!

**Good feature suggestions include:**
- Clear description of the feature
- Use case / why it's needed
- How it might work
- Potential challenges
- Willingness to help implement (optional)

### 📝 Improve Documentation

Documentation is critical for this project!

**You can help by:**
- Fixing typos or unclear instructions
- Adding missing information
- Creating tutorials or guides
- Translating documentation
- Adding diagrams or photos

### 🔧 Submit Code

Want to add features or fix bugs? Great!

**Before coding:**
1. Check existing issues and PRs
2. Discuss major changes in an issue first
3. Fork the repository
4. Create a feature branch

**Code guidelines:**
- Follow existing code style
- Comment complex logic
- Test your changes thoroughly
- Update documentation if needed

## Project Structure

```
eink-family-messenger/
├── firmware/              # ESP32 Arduino code
│   ├── eink_messenger.ino # Main firmware
│   ├── config_example.h   # Configuration template
│   └── README.md          # Firmware documentation
├── backend/               # Node.js server
│   ├── server.js          # Express API
│   ├── public/            # Web interface
│   └── README.md          # Server documentation
├── docs/                  # User documentation
│   ├── QUICKSTART.md      # Getting started
│   ├── HARDWARE.md        # Component guide
│   ├── SHOPPING.md        # Purchase guide
│   ├── ASSEMBLY.md        # Build instructions
│   └── USAGE.md           # Operation guide
└── README.md              # Project overview
```

## Development Setup

### Firmware Development

1. Install Arduino IDE
2. Add ESP32 board support
3. Install required libraries
4. Connect ESP32 via USB
5. Open `firmware/eink_messenger.ino`
6. Make changes and test

### Backend Development

1. Install Node.js (v14+)
2. Navigate to `backend/`
3. Run `npm install`
4. Start server: `node server.js`
5. Make changes and test
6. Use `nodemon` for auto-reload

### Documentation

1. Edit Markdown files
2. Follow existing format
3. Test with Markdown preview
4. Check all links work

## Coding Standards

### Firmware (C/C++)

```cpp
// Use descriptive variable names
int messageCount = 0;  // Good
int mc = 0;           // Bad

// Comment complex logic
// Calculate timeout based on display refresh time
// Display refresh: 2-4s + 10s message display
unsigned long timeout = DISPLAY_REFRESH + MESSAGE_DISPLAY_TIME;

// Error handling
if (!displayReady) {
  Serial.println("ERROR: Display not ready");
  return false;
}

// Constants in CAPS
#define MAX_MESSAGES 10
#define BUTTON_PIN 32
```

### Backend (JavaScript)

```javascript
// Use descriptive names
const deviceStatus = new Map();  // Good
const ds = new Map();            // Bad

// Error handling
try {
  const result = processMessage(data);
} catch (error) {
  logError('Message processing failed', error);
  res.status(500).json({ error: 'Internal error' });
}

// Comments for complex logic
// Mark device offline if no contact for 2 minutes
const timeout = 2 * 60 * 1000;

// Use async/await
async function sendMessage(device, message) {
  try {
    const response = await fetch(url, options);
    return await response.json();
  } catch (error) {
    throw new Error(`Send failed: ${error.message}`);
  }
}
```

### Documentation (Markdown)

- Use clear headings (h1, h2, h3)
- Include code examples
- Add tables for structured data
- Use checkboxes for checklists
- Include troubleshooting sections
- Keep paragraphs concise
- Use bullet points for lists

## Testing

### Firmware Testing

**Before submitting:**
- [ ] Compiles without errors
- [ ] Uploads successfully
- [ ] WiFi connection works
- [ ] All buttons respond
- [ ] Display updates correctly
- [ ] Messages send and receive
- [ ] No memory leaks (run for hours)
- [ ] Serial output is clean

### Backend Testing

**Before submitting:**
- [ ] Server starts without errors
- [ ] All API endpoints work
- [ ] Web interface loads
- [ ] Device registration works
- [ ] Message routing correct
- [ ] No console errors
- [ ] Handles edge cases
- [ ] Cleanup works (24h messages)

### Documentation Testing

**Before submitting:**
- [ ] All links work
- [ ] Code examples are correct
- [ ] Instructions are clear
- [ ] Grammar and spelling checked
- [ ] Formatting renders correctly
- [ ] Images/diagrams display

## Pull Request Process

1. **Fork & Branch**
   ```bash
   git checkout -b feature/your-feature-name
   ```

2. **Make Changes**
   - Write code
   - Test thoroughly
   - Update documentation
   - Add comments

3. **Commit**
   ```bash
   git add .
   git commit -m "Add feature: brief description"
   ```
   
   Use clear commit messages:
   - "Fix: WiFi reconnection issue"
   - "Add: Battery level indicator"
   - "Docs: Improve button wiring guide"
   - "Refactor: Simplify message queue"

4. **Push & PR**
   ```bash
   git push origin feature/your-feature-name
   ```
   
   Then create Pull Request on GitHub

5. **PR Description Should Include:**
   - What does this PR do?
   - Why is this needed?
   - How was it tested?
   - Screenshots (if UI changes)
   - Breaking changes (if any)

## Community Guidelines

### Be Respectful

- Treat everyone with respect
- Welcome newcomers
- Be patient with questions
- Constructive criticism only
- Assume good intentions

### Be Helpful

- Answer questions when you can
- Share your build experiences
- Help troubleshoot issues
- Improve documentation
- Encourage others

### Be Collaborative

- Discuss before major changes
- Accept feedback gracefully
- Acknowledge others' work
- Share credit generously
- Work together toward goals

## Recognition

Contributors will be:
- Listed in project README
- Credited in release notes
- Acknowledged in documentation
- Part of a meaningful project

## Questions?

- **Documentation:** Check README files first
- **Issues:** Search existing GitHub issues
- **Discussions:** Start a GitHub discussion
- **Contact:** Open an issue for other questions

## License

By contributing, you agree that your contributions will be licensed under the MIT License.

---

**Thank you for helping families stay connected!** ❤️

Your contributions make a real difference in people's lives.
