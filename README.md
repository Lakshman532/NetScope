
# NetScope – Network Reliability & Diagnostics Platform

NetScope is a C++ network diagnostics application that evaluates network connectivity, monitors TCP connection performance, and identifies common network problems.

## Features

- DNS resolution supporting IPv4 and IPv6.
- TCP connectivity testing using Windows Winsock.
- Repeated connection performance monitoring.
- Success and failure rate calculations.
- Minimum, maximum, and average connection time.
- Automatic network diagnosis.
- Detection of DNS failures, connection timeouts, and connection refusals.

## Technologies

- C++17
- Windows Winsock API
- GCC / G++
- CMake
- Ninja
- Git and GitHub

## Project Structure

```text
NetScope/
├── include/
│   └── netscope/
│       ├── dns_resolver.h
│       ├── tcp_checker.h
│       ├── monitor.h
│       └── diagnosis.h
├── src/
│   ├── main.cpp
│   ├── dns_resolver.cpp
│   ├── tcp_checker.cpp
│   ├── monitor.cpp
├── reports/

├── CMakeLists.txt
└── README.md

```

## Requirements


- Windows
- MSYS2 UCRT64

- GCC
- CMake

- Ninja


## Installation and Build

Clone the repository:


```bash

git clone https://github.com/Lakshman532/NetScope.git

cd NetScope
```

Configure:

```bash
cmake -S . -B build -G Ninja
```

Build:

```bash

cmake --build build
```

Run:

```bash
./build/netscope.exe
```

## Usage

Enter the following information when prompted:

1. Domain name or IP address.
2. Destination TCP port.
3. Number of test attempts.

NetScope resolves the destination, performs repeated TCP connection tests, calculates performance statistics, and generates a network diagnosis.

## Performance Metrics

- Total attempts
- Successful attempts
- Failed attempts
- Success rate
- Failure rate
- Minimum connection time
- Maximum connection time
- Average connection time

Connection time measures TCP connection establishment time, not ICMP round-trip latency.

## Testing

Tested scenarios include:

- Successful HTTPS connectivity.
- TCP connection timeout.
- DNS resolution failure.
- Successful connection to a local server.
- Connection refusal on a closed local port.

## Future Improvements

- CSV diagnostic report export.
- Historical performance tracking.
- Automated unit tests.
- Additional network diagnostic capabilities.
## Author

Developed as a C++ networking project demonstrating DNS resolution, TCP connectivity, performance monitoring, and network troubleshooting.


