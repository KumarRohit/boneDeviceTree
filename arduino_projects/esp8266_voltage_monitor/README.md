# ESP8266 Voltage Monitor with ZMPT101B

A comprehensive voltage monitoring system using ESP8266 (NodeMCU) and ZMPT101B AC voltage sensor with web interface and real-time monitoring capabilities.

## 🔌 Features

- **Real-time AC voltage monitoring** using ZMPT101B sensor
- **WiFi connectivity** with web-based interface
- **RMS voltage calculation** for accurate AC measurements
- **Statistical tracking** (min, max, current values)
- **RESTful API** for data integration
- **Responsive web interface** for remote monitoring
- **Serial output** for debugging and development
- **Auto-refresh dashboard** with live updates

## 🛠️ Hardware Requirements

### Components
- ESP8266 Development Board (NodeMCU v2 recommended)
- ZMPT101B AC Voltage Sensor Module
- Jumper wires
- Breadboard (optional)
- USB cable for programming

### Wiring Diagram

```
ZMPT101B    ->    ESP8266 (NodeMCU)
---------         ------------------
VCC             ->    3.3V
GND             ->    GND
OUT             ->    A0 (Analog Input)
```

### ZMPT101B Specifications
- Input Voltage: AC 0-250V
- Output: Analog voltage (0-5V)
- Accuracy: ±1%
- Frequency: 50/60Hz
- Isolation: 3000V

## 💻 Software Setup

### Prerequisites
- PlatformIO IDE or Arduino IDE
- ESP8266 board package
- Required libraries (auto-installed with PlatformIO)

### Installation

1. **Clone or download this project**
2. **Open in PlatformIO**
3. **Configure WiFi credentials** in `src/main.cpp`:
   ```cpp
   const char* ssid = "YOUR_WIFI_SSID";
   const char* password = "YOUR_WIFI_PASSWORD";
   ```
4. **Build and upload** to ESP8266
5. **Open Serial Monitor** (115200 baud) to view system status

### Library Dependencies
- `ArduinoJson` - JSON handling for API responses
- `ESP8266WiFi` - WiFi connectivity
- `ESP8266WebServer` - Web server functionality

## 🚀 Usage

### Getting Started
1. **Power on** the ESP8266 with connected ZMPT101B
2. **Check Serial Monitor** for WiFi connection status
3. **Access web interface** at the displayed IP address
4. **Monitor voltage readings** in real-time

### Web Interface
- **Dashboard**: Real-time voltage display
- **Statistics**: Min/Max voltage tracking
- **System Info**: Device status and connectivity
- **API Endpoints**: `/api/voltage`, `/api/info`

### API Usage

#### Get Voltage Data
```http
GET /api/voltage
```
Response:
```json
{
  "current": 230.45,
  "max": 235.67,
  "min": 225.12,
  "timestamp": 12345678,
  "wifi_connected": true,
  "sample_count": 100
}
```

#### Get System Information
```http
GET /api/info
```
Response:
```json
{
  "chip_id": 12345678,
  "free_heap": 45000,
  "wifi_ssid": "MyNetwork",
  "ip_address": "192.168.1.100",
  "uptime": 3600000
}
```

## ⚙️ Configuration

### Calibration
Adjust the `CALIBRATION_FACTOR` in `src/main.cpp` for accurate readings:
```cpp
const float CALIBRATION_FACTOR = 1.0; // Adjust based on your setup
```

### Sampling Settings
- `SAMPLE_COUNT`: Number of samples for RMS calculation (default: 100)
- `SAMPLE_DELAY`: Delay between samples in ms (default: 1)
- `READING_INTERVAL`: Time between voltage readings in ms (default: 1000)

### Voltage Scaling
The system automatically scales the sensor output for typical AC voltages. Modify `AC_VOLTAGE_SCALE_FACTOR` if needed.

## 🔧 Development

### Project Structure
```
esp8266_voltage_monitor/
├── src/
│   └── main.cpp              # Main application code
├── include/
│   └── config.h              # Configuration constants
├── lib/                      # Private libraries
├── platformio.ini            # PlatformIO configuration
└── README.md                # This file
```

### Building
```bash
# Using PlatformIO CLI
pio run

# Upload to device
pio run --target upload

# Monitor serial output
pio device monitor
```

### Customization
- Modify `config.h` for easy configuration changes
- Extend the web interface in `handleRoot()` function
- Add new API endpoints for additional functionality
- Implement data logging or cloud connectivity

## 🛡️ Safety Considerations

⚠️ **Important Safety Notes:**
- ZMPT101B provides electrical isolation, but exercise caution
- Never directly connect ESP8266 to mains voltage
- Use appropriate enclosures for permanent installations
- Test with low voltages before connecting to mains
- Follow local electrical codes and regulations

## 🐛 Troubleshooting

### Common Issues

1. **WiFi Connection Failed**
   - Check SSID and password
   - Verify WiFi signal strength
   - Check for special characters in credentials

2. **Inaccurate Voltage Readings**
   - Calibrate using known voltage source
   - Adjust `CALIBRATION_FACTOR`
   - Check sensor connections

3. **Web Interface Not Loading**
   - Verify IP address in Serial Monitor
   - Check firewall settings
   - Ensure ESP8266 and client are on same network

4. **Compilation Errors**
   - Update PlatformIO libraries
   - Check ESP8266 board package version
   - Verify all dependencies are installed

### Debug Mode
Enable detailed debugging by setting:
```cpp
#define DEBUG_ENABLED true
```

## 📈 Future Enhancements

- [ ] Data logging to SD card or cloud
- [ ] Email/SMS alerts for voltage anomalies
- [ ] Historical data visualization
- [ ] Multiple sensor support
- [ ] MQTT integration
- [ ] Mobile app development
- [ ] Power quality analysis

## 📄 License

This project is open source and available under the MIT License.

## 🤝 Contributing

Contributions are welcome! Please feel free to submit pull requests or open issues for bugs and feature requests.

## 📞 Support

For questions and support:
- Check the troubleshooting section above
- Review the code comments for implementation details
- Open an issue for bugs or feature requests

---

**Happy Monitoring!** 🔌⚡