# 🔐 Secure Real-Time IoT Data Transmitter

A high-performance and secure real-time IoT telemetry system built on the ESP32 using FreeRTOS multi-tasking, AES-128 encryption, and Bluetooth communication for reliable low-latency sensor data transmission.

---

## 🚀 Project Overview

This project demonstrates a secure embedded IoT architecture capable of acquiring, encrypting, and transmitting sensor data in real time using the Espressif Systems ESP32 microcontroller.

The system leverages FreeRTOS task scheduling and thread-safe inter-task communication to ensure efficient concurrency, synchronization, and reliable telemetry delivery.

---

## ✨ Key Features

- ⚡ Real-time sensor acquisition using FreeRTOS multi-tasking
- 🔄 Thread-safe Queue-based inter-task communication
- 🔐 Hardware-accelerated AES-128 encryption using mbedTLS
- 📡 Secure Bluetooth telemetry transmission
- 🧠 Low-latency embedded architecture for efficient task synchronization
- 🛡️ Protection against wireless interception and insecure communication
- ⚙️ Optimized for embedded real-time performance on ESP32

---

## 🏗️ System Architecture

```text
Sensor Task
     │
     ▼
Thread-Safe Queue
     │
     ▼
AES-128 Encryption Task
     │
     ▼
Bluetooth Transmission Task
     │
     ▼
Secure Real-Time Telemetry
```

---

## 🛠️ Tech Stack

| Technology | Purpose |
|------------|---------|
| ESP32 | Embedded IoT Microcontroller |
| FreeRTOS | Real-time Multi-tasking |
| C/C++ | Embedded Firmware Development |
| mbedTLS | AES-128 Encryption |
| Bluetooth | Wireless Telemetry |
| Arduino IDE | Development Environment |

---

## 🔒 Security Implementation

The project integrates AES-128 encryption through the mbedTLS cryptographic library to secure telemetry packets before wireless transmission.

### Security Benefits:
- 🔐 Encrypted sensor communication
- 🚫 Protection from packet sniffing
- 🛡️ Reduced risk of wireless interception
- ⚡ Hardware-accelerated cryptographic performance

---

## ⚙️ FreeRTOS Task Design

The firmware architecture uses independent FreeRTOS tasks for:

- 📥 Sensor Data Acquisition
- 🔐 Encryption Processing
- 📡 Bluetooth Data Transmission
- 🔄 Queue Synchronization & Task Communication

This modular task separation improves:
- System reliability
- Scalability
- Responsiveness
- Real-time execution efficiency

---

## 📂 Project Structure

```text
secure-realtime-iot-data-transmitter/
│
├── src/
│   └── main.ino
│
├── README.md
├── docs/
├── images/
└── LICENSE
```

---

## 🚀 Getting Started

### Prerequisites

- ESP32 Development Board
- Arduino IDE
- ESP32 Board Package
- Required Libraries:
  - FreeRTOS
  - mbedTLS

---

## 🔧 Installation

1. Clone the repository

```bash
[git clone https://github.com/your-username/secure-realtime-iot-data-transmitter.git](https://github.com/MrAkash/secure-realtime-iot-data-transmitter.git)
```

2. Open the project in Arduino IDE

3. Select ESP32 board

4. Upload firmware to ESP32

---

## 📈 Future Improvements

- ☁️ MQTT Cloud Integration
- 📶 Secure Wi-Fi Telemetry
- 🔄 OTA Firmware Updates
- 📊 Real-time Monitoring Dashboard
- 🔋 Power Optimization

---

## 👨‍💻 Author

**Akash Kadam**

Computer Science Engineer | Embedded Systems & Machine Learning Enthusiast

---

## ⭐ If you found this project useful, consider giving it a star!
