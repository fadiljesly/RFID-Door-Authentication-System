# RFID-Based Door Authentication System 🚪🔐

This project implements a contactless RFID-based door authentication system using Arduino and Embedded C.

The system reads RFID card UIDs using the MFRC522 module, displays them on an I2C LCD, and controls a servo motor to lock or unlock a door based on authentication.

---

## Features
- Contactless RFID authentication
- UID display on 16x2 I2C LCD
- Authorized / unauthorized card detection
- Servo motor–based door locking
- Embedded C implementation on Arduino

---

## Components Used
- Arduino Uno
- MFRC522 RFID Reader
- 16x2 I2C LCD
- Servo Motor
- RFID Cards / Tags

---

## Project Structure
- `Door-Authentication` – RFID UID scanning and display
- `Door-ServoMotor` – UID verification and door lock control

---

## Note
This project is hardware-dependent and requires an Arduino board with peripherals for execution.

---

## Author
**Fadil Jesly**  
B.Tech – Computer Science / IoT  
Jain University