/*
 * E-Ink Family Messenger - ESP32 Firmware
 * 
 * A simple family communication device using e-ink display and physical buttons.
 * Press buttons to send predefined messages to paired devices.
 * 
 * Hardware: ESP32, Waveshare 2.9" e-ink display, 5 push buttons
 * Libraries: GxEPD2, ArduinoJson, WiFi, HTTPClient
 * 
 * Created: 2026
 * License: MIT
 */

#include <WiFi.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>
#include <GxEPD2_BW.h>
#include <Fonts/FreeMonoBold9pt7b.h>
#include <Fonts/FreeMonoBold12pt7b.h>
#include <Fonts/FreeMonoBold18pt7b.h>

#include "config.h"

// Display setup for Waveshare 2.9" (296x128, black/white)
// Adjust the display type based on your specific model
GxEPD2_BW<GxEPD2_290, GxEPD2_290::HEIGHT> display(GxEPD2_290(/*CS=5*/ SS, /*DC=*/ 17, /*RST=*/ 16, /*BUSY=*/ 4));

// Button state tracking
struct Button {
  int pin;
  bool lastState;
  unsigned long lastDebounceTime;
  bool pressed;
  String message;
  String emoji;
};

Button buttons[NUM_BUTTONS] = {
  {BUTTON1_PIN, HIGH, 0, false, BUTTON1_MESSAGE, BUTTON1_EMOJI},
  {BUTTON2_PIN, HIGH, 0, false, BUTTON2_MESSAGE, BUTTON2_EMOJI},
  {BUTTON3_PIN, HIGH, 0, false, BUTTON3_MESSAGE, BUTTON3_EMOJI},
  {BUTTON4_PIN, HIGH, 0, false, BUTTON4_MESSAGE, BUTTON4_EMOJI},
  {BUTTON5_PIN, HIGH, 0, false, BUTTON5_MESSAGE, BUTTON5_EMOJI}
};

// Message storage
struct Message {
  String text;
  String emoji;
  unsigned long timestamp;
  bool displayed;
};

const int MAX_MESSAGES = 10;
Message messageQueue[MAX_MESSAGES];
int messageCount = 0;

// Timing variables
unsigned long lastMessageCheck = 0;
unsigned long lastWiFiCheck = 0;
unsigned long displayTimeout = 0;
bool displayActive = true;

// Status tracking
bool wifiConnected = false;
bool serverReachable = false;
int messagesSent = 0;
int messagesReceived = 0;

void setup() {
  Serial.begin(115200);
  Serial.println("\n\n=== E-Ink Family Messenger ===");
  Serial.println("Firmware Version: 1.0.0");
  
  // Initialize display
  initDisplay();
  
  // Initialize buttons
  initButtons();
  
  // Connect to WiFi
  connectWiFi();
  
  // Register device with server
  registerDevice();
  
  // Show ready message
  showStatus("Ready!", "Press any button");
  
  Serial.println("Setup complete. Device ready.");
}

void loop() {
  unsigned long currentMillis = millis();
  
  // Check WiFi connection periodically
  if (currentMillis - lastWiFiCheck >= WIFI_CHECK_INTERVAL) {
    lastWiFiCheck = currentMillis;
    checkWiFi();
  }
  
  // Check for button presses
  checkButtons();
  
  // Check for new messages from server
  if (currentMillis - lastMessageCheck >= MESSAGE_CHECK_INTERVAL) {
    lastMessageCheck = currentMillis;
    checkMessages();
  }
  
  // Display next message if available
  if (messageCount > 0) {
    displayNextMessage();
  }
  
  // Handle display timeout for power saving
  if (displayActive && displayTimeout > 0 && currentMillis >= displayTimeout) {
    display.hibernate();
    displayActive = false;
    Serial.println("Display hibernated for power saving");
  }
  
  delay(50);
}

void initDisplay() {
  Serial.println("Initializing e-ink display...");
  display.init(115200);
  display.setRotation(1);
  display.setTextColor(GxEPD_BLACK);
  display.setTextWrap(true);
  
  display.setFullWindow();
  display.firstPage();
  do {
    display.fillScreen(GxEPD_WHITE);
    display.setFont(&FreeMonoBold12pt7b);
    display.setCursor(20, 60);
    display.print("E-Ink Messenger");
    display.setFont(&FreeMonoBold9pt7b);
    display.setCursor(20, 90);
    display.print("Starting up...");
  } while (display.nextPage());
  
  displayActive = true;
  displayTimeout = millis() + DISPLAY_TIMEOUT;
  Serial.println("Display initialized");
}

void initButtons() {
  Serial.println("Initializing buttons...");
  for (int i = 0; i < NUM_BUTTONS; i++) {
    pinMode(buttons[i].pin, INPUT_PULLUP);
    Serial.printf("Button %d on pin %d: '%s'\n", i + 1, buttons[i].pin, buttons[i].message.c_str());
  }
  Serial.println("Buttons initialized");
}

void connectWiFi() {
  Serial.print("Connecting to WiFi: ");
  Serial.println(WIFI_SSID);
  
  showStatus("Connecting...", "WiFi setup");
  
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  
  int attempts = 0;
  while (WiFi.status() != WL_CONNECTED && attempts < 30) {
    delay(500);
    Serial.print(".");
    attempts++;
  }
  
  if (WiFi.status() == WL_CONNECTED) {
    wifiConnected = true;
    Serial.println("\nWiFi connected!");
    Serial.print("IP address: ");
    Serial.println(WiFi.localIP());
    showStatus("WiFi Connected", WiFi.localIP().toString());
    delay(2000);
  } else {
    wifiConnected = false;
    Serial.println("\nWiFi connection failed!");
    showStatus("WiFi Failed", "Check config");
    delay(3000);
  }
}

void checkWiFi() {
  bool currentState = (WiFi.status() == WL_CONNECTED);
  
  if (currentState != wifiConnected) {
    wifiConnected = currentState;
    if (!wifiConnected) {
      Serial.println("WiFi disconnected! Attempting to reconnect...");
      WiFi.disconnect();
      WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
    } else {
      Serial.println("WiFi reconnected!");
    }
  }
}

void registerDevice() {
  if (!wifiConnected) {
    Serial.println("Cannot register - no WiFi connection");
    return;
  }
  
  Serial.println("Registering device with server...");
  showStatus("Registering...", "Contacting server");
  
  HTTPClient http;
  String url = String(SERVER_URL) + "/api/register";
  http.begin(url);
  http.addHeader("Content-Type", "application/json");
  
  StaticJsonDocument<200> doc;
  doc["deviceId"] = DEVICE_ID;
  doc["deviceName"] = DEVICE_NAME;
  
  String jsonString;
  serializeJson(doc, jsonString);
  
  int httpCode = http.POST(jsonString);
  
  if (httpCode == 200) {
    String response = http.getString();
    Serial.println("Device registered successfully");
    Serial.println(response);
    serverReachable = true;
  } else {
    Serial.printf("Registration failed: %d\n", httpCode);
    Serial.println(http.getString());
    serverReachable = false;
    showStatus("Server Error", "Check connection");
    delay(2000);
  }
  
  http.end();
}

void checkButtons() {
  unsigned long currentMillis = millis();
  
  for (int i = 0; i < NUM_BUTTONS; i++) {
    int reading = digitalRead(buttons[i].pin);
    
    if (reading != buttons[i].lastState) {
      buttons[i].lastDebounceTime = currentMillis;
    }
    
    if ((currentMillis - buttons[i].lastDebounceTime) > DEBOUNCE_DELAY) {
      if (reading == LOW && !buttons[i].pressed) {
        buttons[i].pressed = true;
        handleButtonPress(i);
      } else if (reading == HIGH) {
        buttons[i].pressed = false;
      }
    }
    
    buttons[i].lastState = reading;
  }
}

void handleButtonPress(int buttonIndex) {
  Serial.printf("Button %d pressed: %s\n", buttonIndex + 1, buttons[buttonIndex].message.c_str());
  
  if (!wifiConnected) {
    showStatus("No WiFi", "Cannot send");
    delay(2000);
    return;
  }
  
  sendMessage(buttons[buttonIndex].message, buttons[buttonIndex].emoji);
}

void sendMessage(String message, String emoji) {
  Serial.print("Sending message: ");
  Serial.println(message);
  
  showStatus("Sending...", message);
  
  HTTPClient http;
  String url = String(SERVER_URL) + "/api/message/send";
  http.begin(url);
  http.addHeader("Content-Type", "application/json");
  
  StaticJsonDocument<300> doc;
  doc["fromDevice"] = DEVICE_ID;
  doc["message"] = message;
  doc["emoji"] = emoji;
  
  String jsonString;
  serializeJson(doc, jsonString);
  
  int httpCode = http.POST(jsonString);
  
  if (httpCode == 200) {
    Serial.println("Message sent successfully");
    messagesSent++;
    showStatus("Sent!", message);
    delay(1500);
  } else {
    Serial.printf("Send failed: %d\n", httpCode);
    Serial.println(http.getString());
    showStatus("Send Failed", "Try again");
    delay(2000);
  }
  
  http.end();
}

void checkMessages() {
  if (!wifiConnected) {
    return;
  }
  
  HTTPClient http;
  String url = String(SERVER_URL) + "/api/message/receive?deviceId=" + DEVICE_ID;
  http.begin(url);
  
  int httpCode = http.GET();
  
  if (httpCode == 200) {
    String response = http.getString();
    
    DynamicJsonDocument doc(2048);
    DeserializationError error = deserializeJson(doc, response);
    
    if (!error) {
      JsonArray messages = doc["messages"];
      
      for (JsonObject msg : messages) {
        String msgText = msg["message"].as<String>();
        String msgEmoji = msg["emoji"].as<String>();
        
        if (messageCount < MAX_MESSAGES) {
          messageQueue[messageCount].text = msgText;
          messageQueue[messageCount].emoji = msgEmoji;
          messageQueue[messageCount].timestamp = millis();
          messageQueue[messageCount].displayed = false;
          messageCount++;
          messagesReceived++;
          
          Serial.print("New message received: ");
          Serial.println(msgText);
        }
      }
    }
  } else if (httpCode != 404) {
    Serial.printf("Message check failed: %d\n", httpCode);
  }
  
  http.end();
}

void displayNextMessage() {
  for (int i = 0; i < messageCount; i++) {
    if (!messageQueue[i].displayed) {
      showMessage(messageQueue[i].emoji, messageQueue[i].text);
      messageQueue[i].displayed = true;
      
      unsigned long displayDuration = MESSAGE_DISPLAY_TIME;
      delay(displayDuration);
      
      shiftMessages();
      break;
    }
  }
}

void shiftMessages() {
  for (int i = 0; i < messageCount - 1; i++) {
    messageQueue[i] = messageQueue[i + 1];
  }
  if (messageCount > 0) {
    messageCount--;
  }
}

void showMessage(String emoji, String message) {
  Serial.println("=== Displaying Message ===");
  Serial.print("Emoji: ");
  Serial.println(emoji);
  Serial.print("Text: ");
  Serial.println(message);
  
  display.setFullWindow();
  display.firstPage();
  do {
    display.fillScreen(GxEPD_WHITE);
    
    display.setFont(&FreeMonoBold18pt7b);
    display.setCursor(20, 40);
    display.print(emoji);
    
    display.setFont(&FreeMonoBold12pt7b);
    int16_t x = 20;
    int16_t y = 75;
    
    String line = "";
    int maxWidth = display.width() - 40;
    
    for (unsigned int i = 0; i < message.length(); i++) {
      char c = message.charAt(i);
      String testLine = line + c;
      
      int16_t x1, y1;
      uint16_t w, h;
      display.getTextBounds(testLine, 0, 0, &x1, &y1, &w, &h);
      
      if (w > maxWidth && line.length() > 0) {
        display.setCursor(x, y);
        display.print(line);
        y += 20;
        line = String(c);
      } else {
        line = testLine;
      }
    }
    
    if (line.length() > 0) {
      display.setCursor(x, y);
      display.print(line);
    }
    
  } while (display.nextPage());
  
  displayActive = true;
  displayTimeout = millis() + DISPLAY_TIMEOUT;
}

void showStatus(String title, String subtitle) {
  display.setFullWindow();
  display.firstPage();
  do {
    display.fillScreen(GxEPD_WHITE);
    
    display.setFont(&FreeMonoBold12pt7b);
    display.setCursor(20, 50);
    display.print(title);
    
    display.setFont(&FreeMonoBold9pt7b);
    display.setCursor(20, 80);
    display.print(subtitle);
    
    drawStatusBar();
    
  } while (display.nextPage());
  
  displayActive = true;
  displayTimeout = millis() + DISPLAY_TIMEOUT;
}

void drawStatusBar() {
  display.setFont(&FreeMonoBold9pt7b);
  int y = display.height() - 10;
  
  if (wifiConnected) {
    display.setCursor(5, y);
    display.print("W");
  }
  
  if (serverReachable) {
    display.setCursor(20, y);
    display.print("S");
  }
  
  display.setCursor(display.width() - 60, y);
  display.print(String(messagesSent));
  display.print("/");
  display.print(String(messagesReceived));
}
