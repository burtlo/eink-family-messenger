/*
 * E-Ink Family Messenger - Configuration File
 * 
 * INSTRUCTIONS:
 * 1. Copy this file to "config.h" in the same directory
 * 2. Update all settings below with your actual values
 * 3. Upload to your ESP32 device
 * 
 * SECURITY NOTE:
 * Never commit config.h to version control if it contains sensitive information!
 * Add "config.h" to your .gitignore file.
 */

#ifndef CONFIG_H
#define CONFIG_H

// ============================================================
// WiFi Configuration
// ============================================================
// Your home WiFi network credentials
#define WIFI_SSID "YOUR_WIFI_SSID"
#define WIFI_PASSWORD "YOUR_WIFI_PASSWORD"

// WiFi connection settings
#define WIFI_CHECK_INTERVAL 30000  // Check WiFi every 30 seconds

// ============================================================
// Server Configuration
// ============================================================
// URL of your backend server (no trailing slash)
// Examples:
//   Local server: "http://192.168.1.100:3000"
//   Raspberry Pi: "http://raspberrypi.local:3000"
//   Cloud server: "https://your-domain.com"
#define SERVER_URL "http://192.168.1.100:3000"

// How often to check for new messages (in milliseconds)
#define MESSAGE_CHECK_INTERVAL 5000  // Check every 5 seconds

// ============================================================
// Device Configuration
// ============================================================
// Unique identifier for this device (must be unique across all devices)
// Use descriptive names like "mom-device", "dad-device", "kitchen-display"
#define DEVICE_ID "device1"

// Human-readable name for this device
#define DEVICE_NAME "Living Room Messenger"

// ============================================================
// Display Configuration
// ============================================================
// E-ink display type: Waveshare 2.9" (296x128 pixels)
// If using a different display, adjust the model in the main .ino file

// Display timeout for power saving (milliseconds)
// Set to 0 to disable power saving
#define DISPLAY_TIMEOUT 300000  // 5 minutes

// How long to show each received message (milliseconds)
#define MESSAGE_DISPLAY_TIME 10000  // 10 seconds

// ============================================================
// Hardware Pin Configuration
// ============================================================
// SPI pins for e-ink display (standard ESP32 SPI pins)
// CS (Chip Select):    GPIO 5  (default SS)
// DC (Data/Command):   GPIO 17
// RST (Reset):         GPIO 16
// BUSY:                GPIO 4
// CLK (SPI Clock):     GPIO 18 (default)
// DIN (SPI MOSI):      GPIO 23 (default)

// Button GPIO pins (using internal pull-up resistors)
// Connect buttons between GPIO and GND
#define BUTTON1_PIN 32
#define BUTTON2_PIN 33
#define BUTTON3_PIN 25
#define BUTTON4_PIN 26
#define BUTTON5_PIN 27

#define NUM_BUTTONS 5

// Button debounce delay (milliseconds)
#define DEBOUNCE_DELAY 50

// ============================================================
// Button Messages Configuration
// ============================================================
// Customize what each button sends
// Format: Message text and emoji/icon

// Button 1 - Love/Miss You
#define BUTTON1_MESSAGE "I love you! ❤️"
#define BUTTON1_EMOJI "❤️"

// Button 2 - Thinking of You
#define BUTTON2_MESSAGE "Thinking of you"
#define BUTTON2_EMOJI "💭"

// Button 3 - On My Way
#define BUTTON3_MESSAGE "On my way home"
#define BUTTON3_EMOJI "🏠"

// Button 4 - Call Me
#define BUTTON4_MESSAGE "Call me when free"
#define BUTTON4_EMOJI "📞"

// Button 5 - Good Night
#define BUTTON5_MESSAGE "Good night! 😴"
#define BUTTON5_EMOJI "🌙"

// ============================================================
// Advanced Configuration
// ============================================================

// HTTP timeout for server requests (milliseconds)
#define HTTP_TIMEOUT 5000

// Serial baud rate for debugging
#define SERIAL_BAUD 115200

// Enable debug logging (comment out to disable)
#define DEBUG_MODE

// Maximum number of messages to queue
#define MAX_MESSAGE_QUEUE 10

// ============================================================
// Display Customization (Optional)
// ============================================================

// Text margins and spacing
#define DISPLAY_MARGIN_X 20
#define DISPLAY_MARGIN_Y 20
#define LINE_SPACING 20

// Font sizes (defined in main file, reference only)
// Small:  FreeMonoBold9pt7b
// Medium: FreeMonoBold12pt7b  
// Large:  FreeMonoBold18pt7b

#endif // CONFIG_H

/*
 * ============================================================
 * COMMON CONFIGURATION SCENARIOS
 * ============================================================
 * 
 * SCENARIO 1: Local Network Testing
 * ----------------------------------
 * WIFI_SSID: Your home WiFi name
 * WIFI_PASSWORD: Your WiFi password
 * SERVER_URL: "http://192.168.1.X:3000" (your computer's local IP)
 * 
 * SCENARIO 2: Raspberry Pi Server
 * --------------------------------
 * SERVER_URL: "http://raspberrypi.local:3000"
 * Or use the Pi's IP: "http://192.168.1.X:3000"
 * 
 * SCENARIO 3: Cloud Deployment
 * -----------------------------
 * SERVER_URL: "https://yourdomain.com"
 * (Ensure your cloud server has HTTPS enabled)
 * 
 * SCENARIO 4: Multiple Devices
 * -----------------------------
 * Device 1: DEVICE_ID "mom-messenger"
 * Device 2: DEVICE_ID "dad-messenger"
 * Then pair them using the web interface
 * 
 * ============================================================
 * TROUBLESHOOTING PIN CONFIGURATIONS
 * ============================================================
 * 
 * If display doesn't work:
 * - Verify SPI connections match your wiring
 * - Check BUSY pin is correct (varies by display model)
 * - Try swapping DC and RST pins if using different wiring
 * 
 * If buttons don't respond:
 * - Verify GPIO pins are not used by other peripherals
 * - Ensure buttons connect GPIO to GND (not VCC)
 * - Increase DEBOUNCE_DELAY if buttons are triggering multiple times
 * - Avoid pins 6-11 (used by Flash memory)
 * - Avoid pin 0 (boot mode selection)
 * 
 * Safe GPIO pins for buttons: 4, 12-15, 16-19, 21-23, 25-27, 32-39
 * (Avoid 34-39 if you need OUTPUT capability - they're input-only)
 * 
 * ============================================================
 * MESSAGE CUSTOMIZATION IDEAS
 * ============================================================
 * 
 * Family with Kids:
 * - "Snack time!" with 🍪
 * - "Homework done!" with ✅
 * - "Come play!" with 🎮
 * 
 * Elderly Care:
 * - "Need help" with 🆘
 * - "Feeling good" with 😊
 * - "Time for medicine" with 💊
 * 
 * Long Distance:
 * - "Missing you" with 💝
 * - "Good morning!" with ☀️
 * - "Sweet dreams" with 🌙
 * 
 * Roommates:
 * - "Pizza tonight?" with 🍕
 * - "Taking out trash" with 🗑️
 * - "Gone to gym" with 💪
 * 
 * ============================================================
 */
