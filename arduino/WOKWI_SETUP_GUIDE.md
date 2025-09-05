# Wokwi Setup Guide for Bus Tracker System

## 🚀 Quick Setup Steps

### 1. Open Wokwi
- Go to [wokwi.com](https://wokwi.com)
- Click "Start Simulating"
- Select "ESP32" project

### 2. Import the Code
- Delete the default code
- Copy and paste the entire `bus_tracker_keypad.ino` code
- The code will automatically detect required libraries

### 3. Import Circuit Diagram
- Click the "diagram.json" tab in Wokwi
- Delete existing content
- Copy and paste the entire `wokwi_keypad_diagram.json` content
- The circuit will automatically appear

### 4. Configure for API Testing
The code is already configured with:
```cpp
const char* ssid = "Wokwi-GUEST";  // Free Wokwi WiFi
const char* password = "";         // No password needed
const char* serverURL = "http://localhost:3000/api/bus/markBusStatus";
```

### 5. Start Simulation
- Click the green "Play" button
- Open Serial Monitor (bottom panel)
- Set baud rate to 115200

## 📱 How to Use the Keypad

### Step-by-Step Process:
1. **Enter Bus ID**: Press numbers (e.g., `1`, `2`, `3`)
2. **Confirm Bus ID**: Press `#`
3. **Enter Bus Stand ID**: Press letters/numbers (e.g., `C`, `S`, `0`, `0`, `1`)
4. **Confirm Bus Stand ID**: Press `#`
5. **Set Status**: Press `A` for Arrived or `D` for Departed
6. **Reset**: Press `*` anytime to start over

### Example Usage:
```
Enter Bus ID: 1#
Enter Bus Stand ID: CS001#
Press A for Arrived or D for Departed: A
✓ Status updated successfully!
```

## 🔧 Circuit Components

### ESP32 Connections:
- **Keypad Rows**: GPIO 14, 27, 26, 25
- **Keypad Columns**: GPIO 5, 17, 16, 4
- **WiFi LED (Blue)**: GPIO 2
- **Success LED (Green)**: GPIO 18  
- **Error LED (Red)**: GPIO 19

### LED Status Indicators:
- **Blue LED ON**: WiFi connected
- **Green LED Flash**: API request successful
- **Red LED Flash**: API request failed

## 🌐 API Integration

### Request Format:
```json
{
  "busId": 1,
  "busStandId": "CS001", 
  "status": "arrived",
  "timestamp": 12345
}
```

### Response Handling:
- **Success (200)**: Green LED flashes, shows bus info
- **Error (4xx/5xx)**: Red LED flashes, shows error
- **Network Error**: Red LED flashes, shows connection error

## 🧪 Testing Scenarios

### Test Case 1: Bus Arrival
```
Input: 1# → CS001# → A
Expected: Green LED flash, "Bus arrived" message
```

### Test Case 2: Bus Departure  
```
Input: 2# → CM002# → D
Expected: Green LED flash, "Bus departed" message
```

### Test Case 3: Multiple Stops
```
Input: 1# → CS001# → A → UG003# → D → HJ004# → A
Expected: Sequential status updates for same bus
```

## 🔍 Debugging Tips

### Serial Monitor Output:
- Watch for WiFi connection status
- Monitor API request/response logs
- Check for JSON parsing errors

### Common Issues:
1. **WiFi Not Connecting**: Check Wokwi internet connection
2. **API Errors**: Ensure backend server is running on localhost:3000
3. **Keypad Not Responding**: Verify circuit connections
4. **JSON Errors**: Check server response format

## 📋 Valid Bus Stand IDs
Use these IDs for testing (from your seeded data):
- `CS001` - Central Station
- `CM002` - City Mall  
- `UG003` - University Gate
- `HJ004` - Hospital Junction
- `AT005` - Airport Terminal
- `RS006` - Railway Station
- `BD007` - Bus Depot
- `MS008` - Market Square
- `TP009` - Tech Park
- `RA010` - Residential Area

## 🚦 System States

### State 1: Entering Bus ID
- LEDs: Only WiFi LED (blue) should be on
- Input: Numbers only
- Action: Press `#` to confirm

### State 2: Entering Bus Stand ID  
- LEDs: Only WiFi LED (blue) should be on
- Input: Letters and numbers
- Action: Press `#` to confirm

### State 3: Selecting Status
- LEDs: Only WiFi LED (blue) should be on  
- Input: `A` for arrived, `D` for departed
- Action: Automatic transition after selection

### State 4: API Call
- LEDs: WiFi LED + Success/Error LED flash
- Action: Automatic return to Bus Stand ID entry

## 🎯 Success Indicators
- ✅ Blue LED stays on (WiFi connected)
- ✅ Green LED flashes after successful API call
- ✅ Serial monitor shows "Status updated successfully!"
- ✅ Server response includes bus name and message

Ready to test your bus tracking system in Wokwi! 🚌
