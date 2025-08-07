# ZMPT101B + ESP8266 Voltage Monitoring Circuit

## 🔌 Circuit Overview

This document describes the electrical connections and design considerations for building a voltage monitoring system using the ZMPT101B AC voltage sensor with an ESP8266 microcontroller.

## 📋 Component List

### Main Components
- **ESP8266 Development Board** (NodeMCU v2 recommended)
- **ZMPT101B AC Voltage Sensor Module**
- **10kΩ Resistor** (optional, for voltage divider if needed)
- **100nF Ceramic Capacitor** (optional, for noise filtering)
- **Breadboard or PCB**
- **Jumper Wires**

### Optional Components for Enhanced Design
- **3.3V Linear Regulator** (AMS1117-3.3V)
- **LED Indicator** (3mm or 5mm)
- **220Ω Current Limiting Resistor**
- **Terminal Blocks** for AC input connections
- **Enclosure** (IP20 rated minimum)

## 🔧 Circuit Connections

### Basic Wiring Diagram

```
AC Mains Input (DANGER!)
    |
    |  [ISOLATION TRANSFORMER - ZMPT101B]
    |
ZMPT101B Module          ESP8266 (NodeMCU)
-----------------        ------------------
VCC (3.3V-5V)    -----> 3.3V
GND              -----> GND
OUT (Analog)     -----> A0 (GPIO17)

Optional Connections:
LED Anode        -----> D1 (GPIO5) via 220Ω resistor
LED Cathode      -----> GND
```

### Pin Mapping Table

| ZMPT101B Pin | ESP8266 Pin | Function |
|--------------|-------------|----------|
| VCC          | 3.3V        | Power Supply |
| GND          | GND         | Ground |
| OUT          | A0          | Analog Voltage Output |

## ⚡ ZMPT101B Specifications

### Electrical Characteristics
- **Input Voltage Range**: 0-250V AC RMS
- **Output Voltage Range**: 0-5V DC (proportional)
- **Accuracy**: ±1% (at 25°C)
- **Frequency Range**: 50/60Hz
- **Isolation Voltage**: 3000V AC
- **Operating Temperature**: -25°C to +70°C
- **Response Time**: <500ms

### Transfer Function
```
Vout = (Vin_AC_RMS / 250V) × 5V

Example:
- 230V AC input → ~4.6V DC output
- 120V AC input → ~2.4V DC output
- 0V AC input → 0V DC output
```

## 🛡️ Safety Considerations

### ⚠️ CRITICAL SAFETY WARNINGS

1. **HIGH VOLTAGE DANGER**
   - AC mains voltage can be lethal
   - Only qualified electricians should work with mains connections
   - Use proper isolation and safety equipment

2. **Electrical Isolation**
   - ZMPT101B provides 3000V isolation
   - Never bypass this isolation
   - Ensure proper grounding of all equipment

3. **Enclosure Requirements**
   - Use appropriate IP-rated enclosures
   - Ensure proper ventilation
   - Label all high-voltage connections

### Safety Circuit Enhancements

```
AC Input → Fuse (1A) → ZMPT101B → ESP8266
                ↓
           Earth Ground
```

## 🔬 Circuit Analysis

### Analog Signal Processing

The ZMPT101B outputs a DC voltage proportional to the AC RMS input:

```cpp
// Conversion formula in code
float ac_voltage = (adc_reading / 1024.0) * 3.3 * (250.0 / 5.0);
```

### Noise Filtering (Optional)

For improved accuracy, add a low-pass filter:

```
ZMPT101B OUT ----[10kΩ]----+-----> ESP8266 A0
                            |
                         [100nF]
                            |
                           GND
```

### Calibration Circuit

For precision measurements, implement a voltage divider for calibration:

```
Known AC Source → ZMPT101B → Calibration → ESP8266
                              ↓
                         Reference Multimeter
```

## 📊 PCB Design Considerations

### Layout Guidelines

1. **Isolation Zones**
   - Maintain 5mm minimum clearance between AC and DC sections
   - Use ground planes for noise reduction
   - Route analog signals away from digital switching

2. **Component Placement**
   - Place ZMPT101B close to AC input terminals
   - Keep ESP8266 in low-noise area
   - Use proper via stitching for ground planes

3. **Trace Routing**
   - Use wider traces for power connections (minimum 0.5mm)
   - Keep analog traces short and direct
   - Avoid routing under switching components

### Recommended PCB Stack-up (2-layer)
- **Top Layer**: Components and signal routing
- **Bottom Layer**: Ground plane with power routing

## 🔧 Assembly Instructions

### Step-by-Step Assembly

1. **Prepare Components**
   - Verify all component values
   - Check ZMPT101B orientation
   - Test continuity of connections

2. **Mount ZMPT101B**
   - Secure to PCB or breadboard
   - Ensure proper isolation from other components
   - Connect AC input terminals securely

3. **Connect ESP8266**
   - Verify pin assignments
   - Check power supply voltage (3.3V)
   - Test analog input functionality

4. **Add Optional Components**
   - Install LED indicators
   - Add filtering capacitors
   - Connect terminal blocks

### Testing Procedure

1. **Visual Inspection**
   - Check all solder joints
   - Verify component orientations
   - Ensure no short circuits

2. **Power-On Test**
   - Apply 3.3V to ESP8266
   - Verify current consumption (<200mA)
   - Check LED indicators

3. **Calibration**
   - Use known AC voltage source
   - Compare readings with reference meter
   - Adjust calibration factors in software

## 📈 Performance Optimization

### Measurement Accuracy

To improve measurement accuracy:

1. **Multiple Sampling**
   - Take 100+ samples for RMS calculation
   - Implement proper timing for 50/60Hz
   - Use hardware interrupts for precise timing

2. **Temperature Compensation**
   - Monitor ambient temperature
   - Apply correction factors
   - Use temperature-stable references

3. **Calibration Storage**
   - Store calibration data in EEPROM
   - Implement multi-point calibration
   - Regular calibration verification

### Code Example for RMS Calculation

```cpp
float calculateRMS(int samples = 100) {
    long sum = 0;
    for (int i = 0; i < samples; i++) {
        int reading = analogRead(A0);
        sum += (reading * reading);
        delayMicroseconds(200); // 50Hz sampling
    }
    return sqrt(sum / samples);
}
```

## 🛠️ Troubleshooting Guide

### Common Issues

1. **No Voltage Reading**
   - Check ZMPT101B power supply
   - Verify analog pin connections
   - Test with known AC source

2. **Inaccurate Readings**
   - Calibrate with reference meter
   - Check for noise interference
   - Verify sampling frequency

3. **Unstable Readings**
   - Add filtering capacitors
   - Improve grounding
   - Check for loose connections

### Debug Tools

- **Multimeter**: For voltage verification
- **Oscilloscope**: For signal analysis
- **Serial Monitor**: For real-time debugging
- **Logic Analyzer**: For timing analysis

## 📚 Additional Resources

### Design Tools
- **KiCad**: Free PCB design software
- **Fritzing**: Breadboard and schematic design
- **LTSpice**: Circuit simulation
- **Falstad**: Online circuit simulator

### Reference Documents
- ZMPT101B Datasheet
- ESP8266 Technical Reference
- IEC 61010 Safety Standards
- Local Electrical Codes

---

**⚠️ DISCLAIMER**: This circuit involves potentially dangerous voltages. Always consult with qualified electrical professionals and follow local electrical codes and safety regulations.

**🔒 SAFETY FIRST**: Never work on live circuits. Always disconnect power and verify with appropriate test equipment before handling any electrical connections.