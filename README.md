# Smart-Energy-Meter
IoT Smart Energy Meter with Theft Detection
# Smart Energy Meter with Theft Detection

## Project Description
IoT based Smart Energy Meter with Electricity 
Theft Detection System using ESP32 and Blynk.

## College
Department of Electronics and Communication Engineering

## Components Used
- ESP32 Dev Module
- 2x ACS712 Current Sensor (30A)
- ZMPT101B Voltage Sensor
- Relay Module
- Buzzer
- Blynk IoT App

## Features
- Real time voltage monitoring
- Current monitoring (supply and load)
- Power and energy calculation
- Bill calculation (Rs.8 per unit)
- Electricity theft detection
- Mobile notification via Blynk
- Automatic power cut on theft

## Pin Connections
| Component  | ESP32 Pin |
|------------|-----------|
| ACS712 #1  | GPIO 34   |
| ACS712 #2  | GPIO 35   |
| ZMPT101B   | GPIO 32   |
| Relay      | GPIO 26   |
| Buzzer     | GPIO 27   |

## How it Works
1. ACS712 #1 measures supply current
2. ACS712 #2 measures load current
3. ESP32 compares both values
4. If difference more than 1A = Theft!
5. Relay OFF + Buzzer ON + Blynk Alert!

## Formulas
- Power   = Voltage x Current (Watts)
- Energy  = Power x Time (kWh)
- Bill    = Energy x Rs.8 per unit

## Blynk Virtual Pins
| Pin | Data      |
|-----|-----------|
| V0  | Voltage   |
| V1  | Current 1 |
| V2  | Current 2 |
| V3  | Power     |
| V4  | Energy    |
| V5  | Theft     |
| V6  | Bill      |
| V7  | Relay     |

## Libraries Required
- WiFi.h
- BlynkSimpleEsp32.h

## Research References
1. IoT Based Smart Energy Meter With Theft 
   Detection - JSRT Journal 2025
2. Smart Energy Meter and Theft Detection 
   Using ESP32 - IJRASET Journal
3. Smart Energy Meter with Power Theft 
   Detection - IEEE Xplore 2024

## How to Run
1. Install Arduino IDE
2. Install Blynk library
3. Enter WiFi credentials
4. Enter Blynk Auth Token
5. Upload code to ESP32
6. Open Blynk app to monitor
