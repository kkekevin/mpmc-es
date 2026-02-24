# PI Controller for DC Motor via ESP32 & MQTT to Web Interface
This project demonstrates a closed-loop control system for a DC motor using a PI controller, managed through an ESP32 and a web-based interface.
## Project Overview
In industrial automation, precise DC motor control is vital for system stability. This project addresses that need by implementing a **PI Controller** on an **ESP32** to regulate motor velocity. By leveraging a DC motor coupled with an encoder for feedback, the system achieves closed-loop precision. Communication is managed via the **MQTT protocol**, allowing for a seamless connection between the hardware and a custom **HTML webpage**. This setup enables real-time visualization of the output and setpoint, while also providing the flexibility to tune $K_p$ and $K_i$ parameters on the fly via the web interface. The result is a responsive, satisfied control system where the hardware and software work in harmony to maintain stable velocity.

---

## Hardware Components
* **ESP32:** The brain of the system, handling PI calculations and Wi-Fi/MQTT communication.
* **DC Motor:** The primary actuator.
* **Encoder:** Coupled to the motor to provide precise velocity feedback.
* **Potentiometer:** Used for local, manual setpoint (velocity) adjustment.

---

## Functionalities
* **Velocity Control via Potentiometer:** Rotate the physical potentiometer to set the target speed in real-time.
* **Remote Parameter Tuning:** Modify **$K_p$** and **$K_i$** gains directly through the webpage without needing to re-upload code.
* **Live Monitoring:** A web-based dashboard to visualize the motor output and observe it latching onto the specific setpoint.
* **Bidirectional Communication:** Uses MQTT to send telemetry (velocity/setpoint) and receive commands (PI gains).

---

## Control Logic
The system utilizes a Proportional-Integral (PI) algorithm to minimize the error between the desired setpoint and the actual encoder feedback:

$$u(t) = K_p e(t) + K_i \int_{0}^{t} e(\tau) d\tau$$

The ESP32 processes this at high frequency, ensuring the motor reacts instantly to load changes or setpoint updates.

---

## Setup & Usage
1.  **Hardware:** Connect the DC motor to your driver and wire the encoder and potentiometer to the ESP32 GPIOs.
2.  **MQTT Broker:** Ensure you have access to an MQTT broker (e.g., Mosquitto or HiveMQ).
3.  **Firmware:** Upload the ESP32 code, ensuring Wi-Fi and MQTT credentials are correct.
4.  **Web Dashboard:** Open the provided `index.html` in any browser to start monitoring and tuning.
