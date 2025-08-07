#ifndef CONFIG_H
#define CONFIG_H

// WiFi Configuration
#define DEFAULT_SSID "YOUR_WIFI_SSID"
#define DEFAULT_PASSWORD "YOUR_WIFI_PASSWORD"
#define WIFI_TIMEOUT_MS 10000
#define WIFI_RETRY_ATTEMPTS 20

// ZMPT101B Sensor Configuration
#define VOLTAGE_SENSOR_PIN A0
#define SENSOR_VREF 3.3f
#define ADC_RESOLUTION 1024.0f
#define ZMPT101B_SENSITIVITY 1000.0f  // mV/A
#define DEFAULT_CALIBRATION_FACTOR 1.0f
#define AC_VOLTAGE_SCALE_FACTOR 100.0f

// Sampling Configuration
#define SAMPLE_COUNT 100
#define SAMPLE_DELAY_MS 1
#define READING_INTERVAL_MS 1000
#define RMS_CALCULATION true

// Web Server Configuration
#define WEB_SERVER_PORT 80
#define API_UPDATE_INTERVAL_MS 2000

// Serial Configuration
#define SERIAL_BAUD_RATE 115200
#define DEBUG_ENABLED true

// System Configuration
#define WATCHDOG_DELAY_MS 10
#define STATISTICS_RESET_ON_STARTUP false

// Voltage Thresholds (for alerts/monitoring)
#define LOW_VOLTAGE_THRESHOLD 200.0f   // Volts
#define HIGH_VOLTAGE_THRESHOLD 250.0f  // Volts
#define VOLTAGE_STABILITY_THRESHOLD 5.0f // Volt variation

#endif // CONFIG_H