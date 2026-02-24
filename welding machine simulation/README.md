# Welding Process Supervisor (Arduino & Python)

This project simulates a **welding machine monitoring and control system** using an Arduino-based embedded platform and a Python supervisory interface. The Arduino performs signal acquisition, relay control, and local visualization through an OLED display (HMI). A Python-based desktop GUI communicates with the Arduino via serial port to provide advanced monitoring, calibration, plotting, and supervisory control.

---

## System Architecture

### Arduino (Embedded Layer)
- Reads analog sensors  
- Processes measurement data  
- Controls relays  
- Displays parameters on OLED  
- Sends formatted data via Serial  

### Python (Supervisory Layer)
- Connects via serial communication  
- Receives real-time data  
- Displays live values  
- Plots dynamic graphs  
- Controls relays  
- Performs sensor calibration  

---

## Hardware Used

The project integrates various analog and digital components to simulate a complete welding power source environment:

| Component | Function |
| :--- | :--- |
| **Arduino Uno** | Main microcontroller for data acquisition and relay logic. |
| **OLED Display (I2C)** | Local HMI to display parameters in real-time at the machine. |
| **LM35 Sensor** | Precision centigrade temperature sensor ($^\circ C$). |
| **Potentiometer** | Simulates wire feed speed or motor RPM control. |
| **ACS712 Sensor** | Hall-effect based linear current sensor (Amperes). |
| **2 Relays** | Controls high-power stages (e.g., Gas solenoid or Transformer). |
| **1 Optocoupler** | Provides electrical isolation for external trigger signals. |

---

## 📊 Data Protocol
The Arduino streams data packets to the PC using a structured string format for robust parsing:
`V:[val]:I:[val]:T:[val]:RPM:[val]`
