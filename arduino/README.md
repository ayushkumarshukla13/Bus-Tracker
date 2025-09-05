# Bus Tracker Arduino Code

## Overview
Complete Arduino code for ESP32-based bus tracking system using RFID technology.

## Hardware Components
- **ESP32 DevKit V1** - Main microcontroller
- **MFRC522 RFID Reader** - Detects bus stand tags
- **RFID Cards/Tags** - Placed at each bus stand
- **LEDs** - Status indicators (Blue: WiFi, Green: Arrived, Red: Departed)
- **Resistors** - 220Ω for LED current limiting

## Pin Connections
```
MFRC522 RFID Reader:
- VCC → ESP32 3.3V
- GND → ESP32 GND
- SDA → ESP32 GPIO 21
- SCK → ESP32 GPIO 18
- MOSI → ESP32 GPIO 23
- MISO → ESP32 GPIO 19
- RST → ESP32 GPIO 22

Status LEDs:
- Blue LED (WiFi) → GPIO 2 + 220Ω resistor → GND
- Green LED (Arrived) → GPIO 4 + 220Ω resistor → GND
- Red LED (Departed) → GPIO 5 + 220Ω resistor → GND
```

## RFID Card Mapping
Each bus stand has a unique RFID card with mapped UID:

| Bus Stand | RFID UID | Bus Stand ID |
|-----------|----------|--------------|
| Central Station | A1B2C3D4 | CS001 |
| City Mall | E5F6G7H8 | CM002 |
| University Gate | I9J0K1L2 | UG003 |
| Hospital Junction | M3N4O5P6 | HJ004 |
| Airport Terminal | Q7R8S9T0 | AT005 |
| Railway Station | U1V2W3X4 | RS006 |
| Bus Depot | Y5Z6A7B8 | BD007 |
| Market Square | C9D0E1F2 | MS008 |
| Tech Park | G3H4I5J6 | TP009 |
| Residential Area | K7L8M9N0 | RA010 |

## Configuration
Before uploading, modify these variables in the code:
```cpp
const int BUS_ID = 1;                    // Unique bus identifier
const String BUS_NAME = "City Express 1"; // Bus name
const char* ssid = "YOUR_WIFI_SSID";     // WiFi network name
const char* password = "YOUR_PASSWORD";   // WiFi password
```

## API Integration
The system automatically sends HTTP PUT requests to:
```
http://localhost:3000/api/bus/markBusStatus
```

JSON payload:
```json
{
  "busStandId": "CS001",
  "status": "arrived",
  "busId": 1,
  "timestamp": 12345,
  "busName": "City Express 1"
}
```

## How It Works
1. **Startup**: ESP32 connects to WiFi and initializes RFID reader
2. **Detection**: When bus approaches a stand, RFID reader detects the tag
3. **Arrival**: System sends "arrived" status to backend API
4. **Timeout**: After 30 seconds, automatically sends "departed" status
5. **Status LEDs**: Visual feedback for WiFi connection and bus status

## Wokwi Simulation
1. Open [Wokwi.com](https://wokwi.com)
2. Create new ESP32 project
3. Copy the `bus_tracker.ino` code
4. Import `wokwi_diagram.json` for circuit layout
5. Add RFID cards and set their UIDs to match the mapping table
6. Start simulation and monitor serial output

## Testing
1. **Serial Monitor**: Open at 115200 baud to see debug output
2. **RFID Cards**: Simulate different bus stands by changing card UIDs
3. **API Calls**: Monitor backend logs for incoming status updates
4. **LED Status**: 
   - Blue ON = WiFi connected
   - Green ON = Bus arrived at station
   - Red ON = Bus departed from station

## Troubleshooting
- **WiFi Issues**: Check SSID/password, ensure network is available
- **RFID Not Reading**: Verify wiring, check power supply
- **API Errors**: Ensure backend server is running on localhost:3000
- **No Response**: Check serial monitor for error messages

## Multiple Buses
To deploy multiple buses:
1. Change `BUS_ID` and `BUS_NAME` for each bus
2. Upload modified code to each ESP32
3. Each bus will have unique identification in the system
