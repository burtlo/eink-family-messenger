# E-Ink Family Messenger - Backend Server

Node.js Express server for managing devices, message routing, and device pairing.

## Table of Contents

- [Features](#features)
- [Prerequisites](#prerequisites)
- [Installation](#installation)
- [Configuration](#configuration)
- [Running the Server](#running-the-server)
- [Deployment Options](#deployment-options)
- [API Documentation](#api-documentation)
- [Testing](#testing)
- [Troubleshooting](#troubleshooting)

---

## Features

- ✅ Device registration and management
- ✅ Device pairing system
- ✅ Message routing between paired devices
- ✅ Real-time device status monitoring
- ✅ Automatic message cleanup (24-hour expiry)
- ✅ Web-based control panel
- ✅ RESTful API
- ✅ CORS enabled for cross-origin requests
- ✅ In-memory data storage (easily extendable to database)

---

## Prerequisites

### Software Required

- **Node.js** (v14.0.0 or later)
- **npm** (v6.0.0 or later)

### Check Your Versions

```bash
node --version
npm --version
```

### Install Node.js

If you don't have Node.js installed:

**Windows/Mac:**
- Download from: https://nodejs.org/
- Install the LTS (Long Term Support) version

**Linux (Ubuntu/Debian):**
```bash
curl -fsSL https://deb.nodesource.com/setup_lts.x | sudo -E bash -
sudo apt-get install -y nodejs
```

**Raspberry Pi:**
```bash
curl -fsSL https://deb.nodesource.com/setup_lts.x | sudo -E bash -
sudo apt-get install -y nodejs
```

---

## Installation

### Step 1: Navigate to Backend Folder

```bash
cd eink-family-messenger/backend
```

### Step 2: Install Dependencies

```bash
npm install
```

This will install:
- `express` - Web framework
- `cors` - Cross-Origin Resource Sharing support

### Step 3: Create package.json (if not present)

If you don't have a `package.json`, create one:

```bash
npm init -y
```

Then install dependencies:

```bash
npm install express cors
```

---

## Configuration

### Environment Variables

Create a `.env` file (optional):

```bash
PORT=3000
NODE_ENV=production
```

### Port Configuration

By default, the server runs on port **3000**. To change:

```javascript
// In server.js
const PORT = process.env.PORT || 3000;
```

Or set environment variable:

```bash
PORT=8080 node server.js
```

---

## Running the Server

### Development Mode

For development with auto-restart on file changes:

```bash
npm install -g nodemon
nodemon server.js
```

### Production Mode

Standard node execution:

```bash
node server.js
```

### Expected Output

```
===========================================
  E-Ink Family Messenger Server
===========================================
  Server running on port 3000
  Local:   http://localhost:3000
  Network: http://192.168.1.100:3000
===========================================

API Endpoints:
  POST   /api/register          - Register device
  GET    /api/devices           - List devices
  POST   /api/pair              - Pair devices
  POST   /api/unpair            - Unpair devices
  POST   /api/message/send      - Send message
  GET    /api/message/receive   - Receive messages
  GET    /api/health            - Health check
  GET    /api/stats             - Statistics
===========================================
```

### Access the Web Interface

Open your browser:
- Local: http://localhost:3000
- Network: http://YOUR_IP_ADDRESS:3000

---

## Deployment Options

### Option 1: Local Development (Windows/Mac/Linux)

Best for testing and development.

```bash
node server.js
```

**Pros:**
- Easy setup
- Quick testing

**Cons:**
- Server stops when computer sleeps
- Only accessible on local network

---

### Option 2: Raspberry Pi (Recommended for Home Use)

Perfect for always-on home server.

#### Setup Steps

1. **Install Node.js on Pi:**
```bash
curl -fsSL https://deb.nodesource.com/setup_lts.x | sudo -E bash -
sudo apt-get install -y nodejs
```

2. **Copy project to Pi:**
```bash
scp -r backend/ pi@raspberrypi.local:/home/pi/eink-messenger/
```

3. **SSH into Pi:**
```bash
ssh pi@raspberrypi.local
cd /home/pi/eink-messenger/backend
```

4. **Install dependencies:**
```bash
npm install
```

5. **Run server:**
```bash
node server.js
```

#### Create systemd Service (Auto-start on boot)

Create service file:

```bash
sudo nano /etc/systemd/system/eink-messenger.service
```

Add this content:

```ini
[Unit]
Description=E-Ink Family Messenger Server
After=network.target

[Service]
Type=simple
User=pi
WorkingDirectory=/home/pi/eink-messenger/backend
ExecStart=/usr/bin/node server.js
Restart=always
RestartSec=10
StandardOutput=journal
StandardError=journal

[Install]
WantedBy=multi-user.target
```

Enable and start service:

```bash
sudo systemctl enable eink-messenger
sudo systemctl start eink-messenger
```

Check status:

```bash
sudo systemctl status eink-messenger
```

View logs:

```bash
sudo journalctl -u eink-messenger -f
```

---

### Option 3: Cloud Deployment

For remote access outside your home network.

#### Heroku Deployment

1. **Install Heroku CLI:**
```bash
npm install -g heroku
```

2. **Login to Heroku:**
```bash
heroku login
```

3. **Create Heroku app:**
```bash
cd backend
heroku create your-app-name
```

4. **Create Procfile:**
```
web: node server.js
```

5. **Deploy:**
```bash
git init
git add .
git commit -m "Initial commit"
git push heroku master
```

6. **Open app:**
```bash
heroku open
```

#### DigitalOcean/AWS/Google Cloud

1. Create a small VM instance ($5-10/month)
2. SSH into instance
3. Install Node.js
4. Clone repository
5. Install dependencies
6. Run with PM2:

```bash
npm install -g pm2
pm2 start server.js --name eink-messenger
pm2 save
pm2 startup
```

#### Nginx Reverse Proxy (Optional)

For HTTPS and custom domain:

```nginx
server {
    listen 80;
    server_name yourdomain.com;

    location / {
        proxy_pass http://localhost:3000;
        proxy_http_version 1.1;
        proxy_set_header Upgrade $http_upgrade;
        proxy_set_header Connection 'upgrade';
        proxy_set_header Host $host;
        proxy_cache_bypass $http_upgrade;
    }
}
```

---

## API Documentation

### Base URL

```
http://localhost:3000/api
```

### Endpoints

#### 1. Health Check

**GET** `/api/health`

Check server status.

**Response:**
```json
{
  "status": "ok",
  "timestamp": "2026-08-15T03:00:00.000Z",
  "uptime": 3600,
  "stats": {
    "devices": 2,
    "pairings": 1,
    "messages": 5
  }
}
```

---

#### 2. Register Device

**POST** `/api/register`

Register a new device.

**Request:**
```json
{
  "deviceId": "living-room",
  "deviceName": "Living Room Messenger"
}
```

**Response:**
```json
{
  "success": true,
  "message": "Device registered successfully",
  "device": {
    "deviceId": "living-room",
    "deviceName": "Living Room Messenger",
    "registeredAt": "2026-08-15T03:00:00.000Z",
    "lastSeen": "2026-08-15T03:00:00.000Z"
  }
}
```

---

#### 3. Get All Devices

**GET** `/api/devices`

List all registered devices with status.

**Response:**
```json
{
  "success": true,
  "count": 2,
  "devices": [
    {
      "deviceId": "device1",
      "deviceName": "Living Room",
      "registeredAt": "2026-08-15T03:00:00.000Z",
      "lastSeen": "2026-08-15T03:05:00.000Z",
      "status": {
        "online": true,
        "lastSeen": "2026-08-15T03:05:00.000Z",
        "messagesSent": 10,
        "messagesReceived": 8
      }
    }
  ]
}
```

---

#### 4. Get Device Status

**GET** `/api/device/:deviceId/status`

Get detailed status for a specific device.

**Response:**
```json
{
  "success": true,
  "device": {
    "deviceId": "device1",
    "deviceName": "Living Room"
  },
  "status": {
    "online": true,
    "lastSeen": "2026-08-15T03:05:00.000Z",
    "messagesSent": 10,
    "messagesReceived": 8
  },
  "pairedWith": ["device2"],
  "pendingMessages": 2
}
```

---

#### 5. Pair Devices

**POST** `/api/pair`

Create a pairing between two devices.

**Request:**
```json
{
  "device1": "living-room",
  "device2": "bedroom"
}
```

**Response:**
```json
{
  "success": true,
  "message": "Devices paired successfully",
  "pairing": {
    "device1": "living-room",
    "device2": "bedroom",
    "pairedAt": "2026-08-15T03:00:00.000Z"
  }
}
```

---

#### 6. Unpair Devices

**POST** `/api/unpair`

Remove a pairing between two devices.

**Request:**
```json
{
  "device1": "living-room",
  "device2": "bedroom"
}
```

**Response:**
```json
{
  "success": true,
  "message": "Devices unpaired successfully"
}
```

---

#### 7. Get All Pairings

**GET** `/api/pairings`

List all device pairings.

**Response:**
```json
{
  "success": true,
  "count": 1,
  "pairings": [
    {
      "device1": "living-room",
      "device2": "bedroom",
      "pairedAt": "2026-08-15T03:00:00.000Z"
    }
  ]
}
```

---

#### 8. Send Message

**POST** `/api/message/send`

Send a message from one device to all paired devices.

**Request:**
```json
{
  "fromDevice": "living-room",
  "message": "I love you!",
  "emoji": "❤️"
}
```

**Response:**
```json
{
  "success": true,
  "message": "Message sent successfully",
  "deliveredTo": ["bedroom"],
  "count": 1
}
```

---

#### 9. Receive Messages

**GET** `/api/message/receive?deviceId=bedroom`

Retrieve pending messages for a device.

**Response:**
```json
{
  "success": true,
  "count": 1,
  "messages": [
    {
      "id": "msg_123456",
      "fromDevice": "living-room",
      "message": "I love you!",
      "emoji": "❤️",
      "timestamp": 1723689600000,
      "delivered": true
    }
  ]
}
```

---

#### 10. Get Statistics

**GET** `/api/stats`

Get system-wide statistics.

**Response:**
```json
{
  "success": true,
  "stats": {
    "totalDevices": 2,
    "onlineDevices": 2,
    "totalPairings": 1,
    "totalMessagesSent": 25,
    "pendingMessages": 0
  }
}
```

---

#### 11. Reset (Testing Only)

**POST** `/api/reset`

Clear all data (use with caution!).

**Response:**
```json
{
  "success": true,
  "message": "All data cleared successfully"
}
```

---

## Testing

### Manual Testing with curl

#### Register a device:
```bash
curl -X POST http://localhost:3000/api/register \
  -H "Content-Type: application/json" \
  -d '{"deviceId":"test1","deviceName":"Test Device 1"}'
```

#### Pair devices:
```bash
curl -X POST http://localhost:3000/api/pair \
  -H "Content-Type: application/json" \
  -d '{"device1":"test1","device2":"test2"}'
```

#### Send message:
```bash
curl -X POST http://localhost:3000/api/message/send \
  -H "Content-Type: application/json" \
  -d '{"fromDevice":"test1","message":"Hello!","emoji":"👋"}'
```

#### Receive messages:
```bash
curl "http://localhost:3000/api/message/receive?deviceId=test2"
```

### Testing with Postman

1. Import collection with above endpoints
2. Test each endpoint
3. Verify responses

### Automated Testing

Create `test.js`:

```javascript
const axios = require('axios');

const API_URL = 'http://localhost:3000/api';

async function runTests() {
  try {
    console.log('Testing device registration...');
    await axios.post(`${API_URL}/register`, {
      deviceId: 'test1',
      deviceName: 'Test Device 1'
    });
    
    await axios.post(`${API_URL}/register`, {
      deviceId: 'test2',
      deviceName: 'Test Device 2'
    });
    
    console.log('✅ Device registration successful');
    
    console.log('Testing device pairing...');
    await axios.post(`${API_URL}/pair`, {
      device1: 'test1',
      device2: 'test2'
    });
    
    console.log('✅ Device pairing successful');
    
    console.log('Testing message sending...');
    await axios.post(`${API_URL}/message/send`, {
      fromDevice: 'test1',
      message: 'Test message',
      emoji: '🧪'
    });
    
    console.log('✅ Message sending successful');
    
    console.log('Testing message receiving...');
    const response = await axios.get(`${API_URL}/message/receive?deviceId=test2`);
    console.log(`Received ${response.data.messages.length} messages`);
    
    console.log('✅ All tests passed!');
    
  } catch (error) {
    console.error('❌ Test failed:', error.response?.data || error.message);
  }
}

runTests();
```

Run tests:
```bash
npm install axios
node test.js
```

---

## Troubleshooting

### Server won't start

#### "Port already in use"

**Problem:** Another process is using port 3000

**Solution:**

Find and kill the process:
```bash
# Linux/Mac
lsof -i :3000
kill -9 [PID]

# Windows
netstat -ano | findstr :3000
taskkill /PID [PID] /F
```

Or use a different port:
```bash
PORT=8080 node server.js
```

#### "Cannot find module 'express'"

**Problem:** Dependencies not installed

**Solution:**
```bash
npm install
```

---

### Devices can't connect

#### Check server is running:
```bash
curl http://localhost:3000/api/health
```

#### Check firewall:

**Linux:**
```bash
sudo ufw allow 3000
```

**Windows:**
- Windows Defender Firewall → Advanced Settings
- Inbound Rules → New Rule → Port 3000

**Mac:**
- System Preferences → Security & Privacy → Firewall Options

#### Check network accessibility:

From another computer on the network:
```bash
curl http://192.168.1.100:3000/api/health
```

---

### Messages not routing

#### Verify devices are paired:
```bash
curl http://localhost:3000/api/pairings
```

#### Check device registration:
```bash
curl http://localhost:3000/api/devices
```

#### Verify device IDs match:
- Device firmware config must match server registration

---

### Performance Issues

#### Too many messages in memory

**Solution:** Messages auto-delete after 24 hours

Manual cleanup:
```javascript
// In server.js, reduce cleanup interval
setInterval(cleanupOldMessages, 60 * 60 * 1000); // 1 hour
```

#### Memory usage high

**Solution:** Add database for persistent storage

Example with SQLite:
```bash
npm install better-sqlite3
```

---

## Advanced Configuration

### Add Database Support

Replace in-memory storage with SQLite:

```javascript
const Database = require('better-sqlite3');
const db = new Database('messenger.db');

db.exec(`
  CREATE TABLE IF NOT EXISTS devices (
    deviceId TEXT PRIMARY KEY,
    deviceName TEXT,
    registeredAt TEXT
  )
`);
```

### Add Authentication

Protect API endpoints:

```javascript
const basicAuth = require('express-basic-auth');

app.use(basicAuth({
  users: { 'admin': 'password' },
  challenge: true
}));
```

### Add HTTPS

For production deployment:

```javascript
const https = require('https');
const fs = require('fs');

const options = {
  key: fs.readFileSync('key.pem'),
  cert: fs.readFileSync('cert.pem')
};

https.createServer(options, app).listen(443);
```

---

## Monitoring

### Server Logs

Monitor in real-time:
```bash
# With systemd
sudo journalctl -u eink-messenger -f

# With PM2
pm2 logs eink-messenger
```

### Health Check Endpoint

Monitor with external service:
```bash
curl http://your-server:3000/api/health
```

Set up uptime monitoring with services like:
- UptimeRobot
- Pingdom
- StatusCake

---

## Performance Tuning

### Enable Clustering

Use all CPU cores:

```javascript
const cluster = require('cluster');
const numCPUs = require('os').cpus().length;

if (cluster.isMaster) {
  for (let i = 0; i < numCPUs; i++) {
    cluster.fork();
  }
} else {
  // Start server
}
```

### Enable Compression

```javascript
const compression = require('compression');
app.use(compression());
```

---

## Getting Help

### Log Information to Provide

1. Server logs
2. API endpoint being called
3. Request/response data
4. Node.js version
5. Operating system

### Check Server Status

```bash
curl http://localhost:3000/api/health
```

---

## Next Steps

After setting up the server:

1. ✅ Access web interface at http://localhost:3000
2. ✅ Configure ESP32 devices with server URL
3. ✅ Register devices via firmware
4. ✅ Pair devices using web interface
5. ✅ Send test messages
6. ✅ Monitor device status

**Server is ready!** Proceed to firmware configuration. 🚀
