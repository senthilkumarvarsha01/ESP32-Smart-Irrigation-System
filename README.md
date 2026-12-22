# ESP32-Based Smart Irrigation System

A multidisciplinary mini-project prototype that monitors soil moisture and automatically switches a DC water pump using an ESP32 and relay module.

## Files
- `Smart_Irrigation.ino` – Arduino IDE sketch (Arduino C++).
- `C_Code_Guide.pdf` – PDF containing the sketch and setup notes.
- `Project_Report.docx` – Original 14-page project report supplied by the team.
- `.gitignore` – Ignores common generated and temporary files.

## Hardware and pin connections
- ESP32 development board
- Soil moisture sensor: AO → GPIO 34; GND → GND; VCC → 3V3 only if the sensor supports 3.3 V.
- Relay module: IN1 → GPIO 25; power it according to its rated voltage.
- DC pump with a separate, correctly rated power supply; switch its circuit through the relay contacts.

## Arduino IDE setup
1. Install Arduino IDE and ESP32 board support.
2. Open `Smart_Irrigation.ino`, select the correct ESP32 board and COM port.
3. Open Serial Monitor at 115200 baud and observe readings in dry and moist soil.
4. Calibrate `DRY_VALUE` and `WET_VALUE` using your actual sensor.
5. Set `RELAY_ACTIVE_LOW` according to your relay module.
6. Test sensor and relay without the pump first. Connect the pump only after checking all ratings and wiring.

## Control logic
The sketch starts the pump below 35% estimated moisture and stops it at 55%. These are example thresholds and must be calibrated. The gap is hysteresis to reduce rapid switching. The report describes optional Wi-Fi monitoring, but this starter sketch does not implement a cloud dashboard.

## Safety and limitations
Never power a pump from an ESP32 GPIO or 3.3 V output. Use a separate pump supply with suitable voltage/current capacity. Verify relay contact ratings and sensor output voltage. Keep electronics dry. This is a prototype requiring calibration and repeated testing before unattended use.

## Team
Sarvajith M R, Sadhanaa S, S. Varsha, R. Janani, K. Mathumitha  
KPR Institute of Engineering and Technology – December 2026
