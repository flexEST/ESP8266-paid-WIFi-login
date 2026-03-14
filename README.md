# ESP8266 Wi-Fi Captive Portal

[![Arduino](https://img.shields.io/badge/Platform-Arduino-blue)](https://www.arduino.cc/)  
[![License](https://img.shields.io/badge/License-MIT-green)](LICENSE)

---

## Description
This project sets up an **ESP8266** as a Wi-Fi access point with a **captive portal**. Users connecting to the Wi-Fi are redirected to a web page where they can:

- View and select Wi-Fi usage plans (e.g., 1 hour, 3 hours, 6 hours, 1 day).  
- Enter personal information like full name and phone number.  
- See payment instructions for connecting to Wi-Fi.  
- Admins can view a full registration table with plan, price, registration time, remaining time, and status.

The portal is fully responsive and interactive, built with **HTML, CSS, and JavaScript**. It also includes real-time plan selection and a user registration workflow.

---

## Features
- Captive portal for ESP8266  
- Custom Wi-Fi plans with durations and prices  
- User registration form with full name and phone number  
- Payment information displayed on portal  
- Admin panel to monitor active and expired users  
- Responsive and visually appealing interface  

---

## Getting Started

### Requirements
- ESP8266 board (e.g., NodeMCU, Wemos D1 Mini)  
- Arduino IDE  
- Libraries:
  - `ESP8266WiFi`
  - `ESP8266WebServer`
  - `DNSServer`

### Setup
1. Open the `.ino` file in Arduino IDE.  
2. Update your **Wi-Fi AP credentials**:

```cpp
const char* apSSID = "YOUR_AP_NAME";
const char* apPassword = "YOUR_AP_PASSWORD"; // leave empty for open network
