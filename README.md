# Sentinel - Authentication Log Analyzer

Sentinel is a command-line application written in C++ designed to analyze Linux authentication logs and identify potentially suspicious login activity.

This project was developed as a personal cybersecurity and programming project to strengthen my C++ skills while exploring security monitoring, log analysis, and threat detection.

## Sample Log File

Sentinel includes `auth_sample.log`, a sample Linux authentication log containing simulated login activity. This file is for testing and demonstration purposes. 

The sample data is fabricated and does not contain real authentication records.

## Features

- [x] Interactive command-line menu
- [x] Input validation
- [x] Modular function organization
- [x] Authentication log file reading
- [x] Log entry parsing
- [x] Failed login tracking
- [x] IP-based login attempt analysis
- [x] Brute-force activity detection
- [x] Security report generation

## Architecture 

Data Flow: `log_reader` -> `log_parser` -> `log_analyzer` -> `report_generator`

- `main.cpp` - Interactive CLI menu, user prompts, and program control flow.
- `log_reader.h` - Opens and reads log files line by line, returning explicit file status (`ReadResult`: failed to open, empty, or success).
- `log_parser.h` - Extracts timestamp, status, username, IPv4 address, and port number into `LogEntry` structs while validating IPv4 octets and port range (`1-65535`) and skipping malformed lines.
- `log_analyzer.h` - Gathers per-IP statistics using `std::unordered_map` and `std::set`, flagging brute-force attempts and username enumeration/spraying against user-defined thresholds. 
- `report_generator.h` - Formats summaries and alerts to any `std::ostream`, supporting both terminal output and `.txt` file export with one formatting path. 
- `utilities.h` - Reusable CLI formatting (`printBar`, `centerText`) and integer input validation helper functions.

## Technologies

- C++
- Git
- Linux authentication logs

## Project Status

Sentinel was completed on November 29, 2026.

## Purpose

The goal of Sentinel is to build a practical understanding of C++ programming and the fundamentals of security monitoring through the development of a functional command-line security utility.

## Build & Run

Compile with `g++` (C++17 or newer):

```bash
g++ -std=c++17 -Wall -Wextra *.cpp -o sentinel
```

Run the program:

```bash
./sentinel
```

*(On Windows PowerShell, run `.\sentinel.exe`.)* 
