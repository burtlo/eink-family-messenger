/*
 * E-Ink Family Messenger - Backend Server
 * 
 * Express.js REST API for managing devices, pairing, and message routing
 * 
 * Features:
 * - Device registration and pairing
 * - Message sending and receiving
 * - Device status monitoring
 * - Automatic message cleanup
 * - CORS support for web interface
 * 
 * Created: 2026
 * License: MIT
 */

const express = require('express');
const cors = require('cors');
const path = require('path');

const app = express();
const PORT = process.env.PORT || 3000;

// Middleware
app.use(cors());
app.use(express.json());
app.use(express.static('public'));

// In-memory data storage
// For production, consider using a database (SQLite, MongoDB, etc.)
const devices = new Map();
const pairings = new Map();
const messages = new Map();

// Device status tracking
const deviceStatus = new Map();

// ============================================================
// Utility Functions
// ============================================================

function logInfo(message, data = null) {
  const timestamp = new Date().toISOString();
  console.log(`[${timestamp}] INFO: ${message}`);
  if (data) {
    console.log(JSON.stringify(data, null, 2));
  }
}

function logError(message, error = null) {
  const timestamp = new Date().toISOString();
  console.error(`[${timestamp}] ERROR: ${message}`);
  if (error) {
    console.error(error);
  }
}

function updateDeviceStatus(deviceId, online = true) {
  deviceStatus.set(deviceId, {
    lastSeen: new Date(),
    online: online,
    messagesSent: deviceStatus.get(deviceId)?.messagesSent || 0,
    messagesReceived: deviceStatus.get(deviceId)?.messagesReceived || 0
  });
}

function getPairedDevices(deviceId) {
  const paired = [];
  
  for (const [key, pairing] of pairings.entries()) {
    if (pairing.device1 === deviceId) {
      paired.push(pairing.device2);
    } else if (pairing.device2 === deviceId) {
      paired.push(pairing.device1);
    }
  }
  
  return paired;
}

function cleanupOldMessages() {
  const now = Date.now();
  const maxAge = 24 * 60 * 60 * 1000; // 24 hours
  let cleaned = 0;
  
  for (const [deviceId, msgList] of messages.entries()) {
    const filtered = msgList.filter(msg => {
      const age = now - msg.timestamp;
      return age < maxAge;
    });
    
    cleaned += msgList.length - filtered.length;
    
    if (filtered.length > 0) {
      messages.set(deviceId, filtered);
    } else {
      messages.delete(deviceId);
    }
  }
  
  if (cleaned > 0) {
    logInfo(`Cleaned up ${cleaned} old messages`);
  }
}

// ============================================================
// API Endpoints
// ============================================================

// Health check
app.get('/api/health', (req, res) => {
  res.json({
    status: 'ok',
    timestamp: new Date().toISOString(),
    uptime: process.uptime(),
    stats: {
      devices: devices.size,
      pairings: pairings.size,
      messages: Array.from(messages.values()).reduce((sum, msgs) => sum + msgs.length, 0)
    }
  });
});

// Register a device
app.post('/api/register', (req, res) => {
  try {
    const { deviceId, deviceName } = req.body;
    
    if (!deviceId) {
      return res.status(400).json({
        error: 'Missing required field: deviceId'
      });
    }
    
    const device = {
      deviceId,
      deviceName: deviceName || deviceId,
      registeredAt: new Date(),
      lastSeen: new Date()
    };
    
    devices.set(deviceId, device);
    updateDeviceStatus(deviceId, true);
    
    logInfo(`Device registered: ${deviceId} (${deviceName})`);
    
    res.json({
      success: true,
      message: 'Device registered successfully',
      device: device
    });
    
  } catch (error) {
    logError('Device registration failed', error);
    res.status(500).json({
      error: 'Internal server error',
      message: error.message
    });
  }
});

// Get all registered devices
app.get('/api/devices', (req, res) => {
  try {
    const deviceList = Array.from(devices.values()).map(device => {
      const status = deviceStatus.get(device.deviceId);
      return {
        ...device,
        status: status || { online: false, lastSeen: device.lastSeen }
      };
    });
    
    res.json({
      success: true,
      count: deviceList.length,
      devices: deviceList
    });
    
  } catch (error) {
    logError('Failed to retrieve devices', error);
    res.status(500).json({
      error: 'Internal server error',
      message: error.message
    });
  }
});

// Get device status
app.get('/api/device/:deviceId/status', (req, res) => {
  try {
    const { deviceId } = req.params;
    
    const device = devices.get(deviceId);
    if (!device) {
      return res.status(404).json({
        error: 'Device not found'
      });
    }
    
    const status = deviceStatus.get(deviceId) || {
      online: false,
      lastSeen: device.lastSeen,
      messagesSent: 0,
      messagesReceived: 0
    };
    
    const paired = getPairedDevices(deviceId);
    
    res.json({
      success: true,
      device: device,
      status: status,
      pairedWith: paired,
      pendingMessages: (messages.get(deviceId) || []).length
    });
    
  } catch (error) {
    logError('Failed to retrieve device status', error);
    res.status(500).json({
      error: 'Internal server error',
      message: error.message
    });
  }
});

// Pair two devices
app.post('/api/pair', (req, res) => {
  try {
    const { device1, device2 } = req.body;
    
    if (!device1 || !device2) {
      return res.status(400).json({
        error: 'Missing required fields: device1 and device2'
      });
    }
    
    if (device1 === device2) {
      return res.status(400).json({
        error: 'Cannot pair a device with itself'
      });
    }
    
    if (!devices.has(device1)) {
      return res.status(404).json({
        error: `Device not found: ${device1}`
      });
    }
    
    if (!devices.has(device2)) {
      return res.status(404).json({
        error: `Device not found: ${device2}`
      });
    }
    
    const pairingKey = [device1, device2].sort().join('_');
    
    if (pairings.has(pairingKey)) {
      return res.status(400).json({
        error: 'Devices are already paired'
      });
    }
    
    const pairing = {
      device1,
      device2,
      pairedAt: new Date()
    };
    
    pairings.set(pairingKey, pairing);
    
    logInfo(`Devices paired: ${device1} <-> ${device2}`);
    
    res.json({
      success: true,
      message: 'Devices paired successfully',
      pairing: pairing
    });
    
  } catch (error) {
    logError('Device pairing failed', error);
    res.status(500).json({
      error: 'Internal server error',
      message: error.message
    });
  }
});

// Unpair two devices
app.post('/api/unpair', (req, res) => {
  try {
    const { device1, device2 } = req.body;
    
    if (!device1 || !device2) {
      return res.status(400).json({
        error: 'Missing required fields: device1 and device2'
      });
    }
    
    const pairingKey = [device1, device2].sort().join('_');
    
    if (!pairings.has(pairingKey)) {
      return res.status(404).json({
        error: 'Devices are not paired'
      });
    }
    
    pairings.delete(pairingKey);
    
    logInfo(`Devices unpaired: ${device1} <-> ${device2}`);
    
    res.json({
      success: true,
      message: 'Devices unpaired successfully'
    });
    
  } catch (error) {
    logError('Device unpairing failed', error);
    res.status(500).json({
      error: 'Internal server error',
      message: error.message
    });
  }
});

// Get all pairings
app.get('/api/pairings', (req, res) => {
  try {
    const pairingList = Array.from(pairings.values());
    
    res.json({
      success: true,
      count: pairingList.length,
      pairings: pairingList
    });
    
  } catch (error) {
    logError('Failed to retrieve pairings', error);
    res.status(500).json({
      error: 'Internal server error',
      message: error.message
    });
  }
});

// Send a message
app.post('/api/message/send', (req, res) => {
  try {
    const { fromDevice, message, emoji } = req.body;
    
    if (!fromDevice || !message) {
      return res.status(400).json({
        error: 'Missing required fields: fromDevice and message'
      });
    }
    
    if (!devices.has(fromDevice)) {
      return res.status(404).json({
        error: `Device not found: ${fromDevice}`
      });
    }
    
    updateDeviceStatus(fromDevice, true);
    
    const pairedDevices = getPairedDevices(fromDevice);
    
    if (pairedDevices.length === 0) {
      logInfo(`Message from ${fromDevice} has no recipients (not paired)`);
      return res.status(400).json({
        error: 'Device is not paired with any other devices'
      });
    }
    
    const messageObj = {
      id: Date.now().toString() + Math.random().toString(36).substr(2, 9),
      fromDevice,
      message,
      emoji: emoji || '💬',
      timestamp: Date.now(),
      delivered: false
    };
    
    let deliveredTo = 0;
    
    pairedDevices.forEach(toDevice => {
      if (!messages.has(toDevice)) {
        messages.set(toDevice, []);
      }
      
      messages.get(toDevice).push({ ...messageObj });
      deliveredTo++;
      
      const status = deviceStatus.get(toDevice);
      if (status) {
        status.messagesReceived++;
      }
    });
    
    const senderStatus = deviceStatus.get(fromDevice);
    if (senderStatus) {
      senderStatus.messagesSent++;
    }
    
    logInfo(`Message sent from ${fromDevice} to ${deliveredTo} device(s): "${message}"`);
    
    res.json({
      success: true,
      message: 'Message sent successfully',
      deliveredTo: pairedDevices,
      count: deliveredTo
    });
    
  } catch (error) {
    logError('Message sending failed', error);
    res.status(500).json({
      error: 'Internal server error',
      message: error.message
    });
  }
});

// Receive messages for a device
app.get('/api/message/receive', (req, res) => {
  try {
    const { deviceId } = req.query;
    
    if (!deviceId) {
      return res.status(400).json({
        error: 'Missing required parameter: deviceId'
      });
    }
    
    if (!devices.has(deviceId)) {
      return res.status(404).json({
        error: `Device not found: ${deviceId}`
      });
    }
    
    updateDeviceStatus(deviceId, true);
    
    const deviceMessages = messages.get(deviceId) || [];
    
    if (deviceMessages.length === 0) {
      return res.json({
        success: true,
        messages: []
      });
    }
    
    deviceMessages.forEach(msg => {
      msg.delivered = true;
    });
    
    const messagesToSend = [...deviceMessages];
    
    messages.set(deviceId, []);
    
    logInfo(`${messagesToSend.length} message(s) retrieved by ${deviceId}`);
    
    res.json({
      success: true,
      count: messagesToSend.length,
      messages: messagesToSend
    });
    
  } catch (error) {
    logError('Message retrieval failed', error);
    res.status(500).json({
      error: 'Internal server error',
      message: error.message
    });
  }
});

// Get statistics
app.get('/api/stats', (req, res) => {
  try {
    const totalMessages = Array.from(deviceStatus.values()).reduce(
      (sum, status) => sum + status.messagesSent,
      0
    );
    
    const onlineDevices = Array.from(deviceStatus.values()).filter(
      status => status.online
    ).length;
    
    res.json({
      success: true,
      stats: {
        totalDevices: devices.size,
        onlineDevices: onlineDevices,
        totalPairings: pairings.size,
        totalMessagesSent: totalMessages,
        pendingMessages: Array.from(messages.values()).reduce(
          (sum, msgs) => sum + msgs.length,
          0
        )
      }
    });
    
  } catch (error) {
    logError('Failed to retrieve stats', error);
    res.status(500).json({
      error: 'Internal server error',
      message: error.message
    });
  }
});

// Clear all data (for testing)
app.post('/api/reset', (req, res) => {
  try {
    devices.clear();
    pairings.clear();
    messages.clear();
    deviceStatus.clear();
    
    logInfo('All data cleared (reset)');
    
    res.json({
      success: true,
      message: 'All data cleared successfully'
    });
    
  } catch (error) {
    logError('Reset failed', error);
    res.status(500).json({
      error: 'Internal server error',
      message: error.message
    });
  }
});

// ============================================================
// Error Handling
// ============================================================

app.use((req, res) => {
  res.status(404).json({
    error: 'Not found',
    message: `Route ${req.method} ${req.path} not found`
  });
});

app.use((err, req, res, next) => {
  logError('Unhandled error', err);
  res.status(500).json({
    error: 'Internal server error',
    message: err.message
  });
});

// ============================================================
// Server Startup
// ============================================================

const server = app.listen(PORT, () => {
  console.log('\n===========================================');
  console.log('  E-Ink Family Messenger Server');
  console.log('===========================================');
  console.log(`  Server running on port ${PORT}`);
  console.log(`  Local:   http://localhost:${PORT}`);
  console.log(`  Network: http://${getLocalIP()}:${PORT}`);
  console.log('===========================================\n');
  console.log('API Endpoints:');
  console.log('  POST   /api/register          - Register device');
  console.log('  GET    /api/devices           - List devices');
  console.log('  POST   /api/pair              - Pair devices');
  console.log('  POST   /api/unpair            - Unpair devices');
  console.log('  POST   /api/message/send      - Send message');
  console.log('  GET    /api/message/receive   - Receive messages');
  console.log('  GET    /api/health            - Health check');
  console.log('  GET    /api/stats             - Statistics');
  console.log('===========================================\n');
  
  logInfo('Server started successfully');
});

// Cleanup old messages every hour
setInterval(cleanupOldMessages, 60 * 60 * 1000);

// Mark devices offline after 2 minutes of inactivity
setInterval(() => {
  const now = Date.now();
  const timeout = 2 * 60 * 1000; // 2 minutes
  
  for (const [deviceId, status] of deviceStatus.entries()) {
    const lastSeen = status.lastSeen.getTime();
    if (now - lastSeen > timeout && status.online) {
      status.online = false;
      logInfo(`Device marked offline: ${deviceId}`);
    }
  }
}, 30 * 1000); // Check every 30 seconds

// Graceful shutdown
process.on('SIGTERM', () => {
  logInfo('SIGTERM received, shutting down gracefully');
  server.close(() => {
    logInfo('Server closed');
    process.exit(0);
  });
});

process.on('SIGINT', () => {
  logInfo('\nSIGINT received, shutting down gracefully');
  server.close(() => {
    logInfo('Server closed');
    process.exit(0);
  });
});

// ============================================================
// Helper Functions
// ============================================================

function getLocalIP() {
  const { networkInterfaces } = require('os');
  const nets = networkInterfaces();
  
  for (const name of Object.keys(nets)) {
    for (const net of nets[name]) {
      if (net.family === 'IPv4' && !net.internal) {
        return net.address;
      }
    }
  }
  
  return 'localhost';
}

module.exports = app;
