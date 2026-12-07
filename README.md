# RK Security Monitor

### Wireless Network Intelligence and Security Assessment

## Project Overview

RK Security Monitor is an ESP32-based wireless network discovery and defensive
assessment tool. It scans nearby 2.4 GHz Wi-Fi networks and presents the
observed network details in a responsive web dashboard hosted by the ESP32.

The dashboard works locally without internet access, external servers, or cloud
services. Its security labels are preliminary assessments based on the
authentication mode advertised by each access point; they are not a complete
security audit.

## Features

### Wireless Network Discovery

- Starts an asynchronous passive Wi-Fi scan on startup and repeats 30 seconds
  after each completed scan.
- Reports SSID when broadcast, BSSID, RSSI, channel, and advertised security
  mode.
- Includes hidden networks in scanning where supported. Their names may not be
  available.
- Displays up to 60 access points while reporting the total detected count.
- Allows a manual scan request, subject to a five-second cooldown.

### Wireless Security Assessment

- Classifies advertised authentication modes as high risk, legacy, modern, or
  requiring review.
- Highlights open and WEP networks, legacy WPA modes, and repeated SSID names.
- Shows guidance based on those observations.
- Does not attempt to connect to, authenticate with, or retrieve credentials
  from nearby networks.

### Dashboard and Network Summary

- Displays access-point counts by security category and by Wi-Fi channel.
- Supports searching by SSID or BSSID and filtering by security category.
- Shows signal levels and the number of clients connected to the
  `RK_Security` access point.
- Refreshes dashboard data every three seconds.
- Adapts to desktop and mobile screen sizes.

### Password Strength Laboratory

- Provides a local, heuristic passphrase-strength estimate based on length,
  character variety, and a small set of common or repeated patterns.
- Runs entirely in the browser. The entered passphrase is not sent to the ESP32
  or stored by the dashboard.
- Is educational only; it is not a password-cracking or breach-checking tool.

## Technologies

| Technology | Purpose |
| --- | --- |
| ESP32 | Wireless scanning and embedded computing |
| C++ and Arduino Framework | Firmware |
| PlatformIO | Build and deployment |
| HTML and CSS | Dashboard structure and styling |
| JavaScript | Dashboard updates and visualizations |
| HTTP and JSON | Local dashboard API |
| Wi-Fi | Wireless scanning and access point |

## System Architecture

```text
        Nearby 2.4 GHz Wi-Fi networks
                    |
          Passive Wi-Fi scanning
                    |
                  ESP32
                    |
          Network data processing
                    |
        Security mode classification
                    |
            Local HTTP API
                    |
        Embedded web dashboard
                    |
       Desktop, iOS, or Android
```

The ESP32 operates in access point and station mode: it hosts the dashboard
while scanning with its Wi-Fi radio. Scanning and serving the dashboard share
the same radio.

## Project Structure

```text
RK_Security_Monitor/
├── src/
│   ├── main.cpp
│   ├── dashboard.h
│   └── SETUP
├── platformio.ini
├── .gitignore
└── README.md
```

| File | Responsibility |
| --- | --- |
| `src/main.cpp` | Wi-Fi scanning, security classification, and HTTP API |
| `src/dashboard.h` | Embedded dashboard, charts, and password-strength lab |
| `src/SETUP` | Setup notes and operating details |
| `platformio.ini` | ESP32 PlatformIO environment |
| `.gitignore` | Excludes generated and private files |

## Hardware and Software Requirements

- A classic ESP32 development board with 2.4 GHz Wi-Fi.
- A USB data cable.
- Visual Studio Code with the PlatformIO IDE extension, or PlatformIO Core.
- A computer or phone with Wi-Fi and a web browser.

No external sensors or additional electronic components are required.

## Installation and Configuration

1. Clone or download the project.
2. Open the project folder containing `platformio.ini` in Visual Studio Code.
3. Install the PlatformIO IDE extension if it is not already installed.
4. Connect the ESP32 over USB.
5. If needed, update `upload_port` and `monitor_port` in `platformio.ini` to
   match the serial port for your board.
6. Before regular use, replace the demonstration access-point password in
   `src/main.cpp` with a unique password.
7. Build and upload the firmware.

The current PlatformIO environment is:

```ini
[env:esp32dev]
platform = espressif32 @ 9.0.0
board = esp32dev
framework = arduino
monitor_speed = 115200
upload_port = COM3
monitor_port = COM3
```

### Build

```sh
pio run
```

### Upload

```sh
pio run -t upload
```

### Serial Monitor

```sh
pio device monitor
```

## Accessing the Dashboard

1. Power on the ESP32.
2. Connect your computer or phone to the `RK_Security` Wi-Fi network.
3. Enter the configured access-point password. The source currently contains
   the demonstration password `ESP32Test123`; change it before regular use.
4. Open <http://192.168.4.1> in a browser.

The access point uses local HTTP and does not provide user authentication.
Anyone who can connect to it can access the dashboard.

## Local API

| Method | Path | Description |
| --- | --- | --- |
| `GET` | `/api/networks` | Returns the latest scan results and scan status as JSON. |
| `POST` | `/api/scan` | Requests a scan; scans already running or within the cooldown are not started. |

The network response includes the detected and displayed counts, scan status,
failure status, and the number of clients associated with the ESP32 access
point. It does not identify those clients.

## Wireless Security Classification

| Advertised mode | Dashboard classification | Notes |
| --- | --- | --- |
| Open or WEP | High | Open networks have no Wi-Fi authentication; WEP is obsolete. |
| WPA or WPA/WPA2 | Legacy | Older or compatibility security modes. |
| WPA2, WPA3, or WPA2/WPA3 | Modern | The mode alone does not guarantee secure configuration. |
| Other or unrecognized | Review | Requires further assessment. |

These are preliminary labels based on advertised authentication modes. They
do not establish whether a network is trustworthy or comprehensively secure.

## Signal and Channel Information

The dashboard reports received signal strength in dBm and counts detected
access points on channels 1 through 14. Signal strength does not directly
represent internet speed or throughput. Channel counts are not airtime
utilization measurements and do not establish actual channel congestion.

## Ethical Use

RK Security Monitor is intended for defensive cybersecurity education and
wireless troubleshooting. Use it responsibly and follow applicable laws and
policies.

The project does not implement unauthorized network access, password
extraction, credential theft, deauthentication, or network disruption.

## Limitations

- Scans 2.4 GHz networks supported by the classic ESP32; it does not scan 5 GHz
  networks.
- Hidden network names may not be available.
- Does not retrieve Wi-Fi passwords or connect to discovered networks.
- Does not measure actual wireless traffic, airtime use, or internet
  performance.
- Repeated SSIDs can be legitimate multi-access-point or mesh deployments.
- Scanning and dashboard traffic share one radio and may affect responsiveness.
- Shows only a count of clients connected to its own access point, not client
  identities or devices on other networks.
- Password-strength results are simple heuristics, not security guarantees.
- The local access point uses a demonstration password in the source and has
  no separate dashboard login.

## Potential Applications

- Home Wi-Fi troubleshooting.
- Networking and defensive cybersecurity education.
- Wireless access-point configuration review.
- Wi-Fi coverage observations.
- Embedded systems and IoT demonstrations.

## Development Roadmap

- [x] Passive Wi-Fi scanning and network detail reporting.
- [x] Security-mode classification and dashboard findings.
- [x] Channel distribution chart, search, and filtering.
- [x] Local password-strength laboratory.
- [ ] Historical scan records and exportable reports.
- [ ] Authorized access-point inventory.
- [ ] Security event notifications and persistent activity logs.
- [ ] Optional administrative authentication.

## Learning Objectives

This project demonstrates practical concepts in:

- Computer networking and wireless architecture.
- Defensive cybersecurity and wireless authentication.
- Embedded systems programming.
- REST-style APIs and JSON.
- Data visualization.
- Internet of Things development.
- Network troubleshooting.

## Developer

**Kajjubi Ramathan**  
BSc Computer Science  
Islamic University in Uganda (IUIU), Kampala Campus, Uganda

Research and development interests include artificial intelligence, software
engineering, computer networking, cybersecurity, IoT, and embedded systems.

## Contributions

Suggestions, bug reports, security improvements, and contributions are
welcome.

---

**RK Security Monitor — Discover. Analyze. Protect.**

Designed and developed in Uganda.
