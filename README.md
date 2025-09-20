# Packet Sniffer (C, Linux)

A lightweight **raw socket packet sniffer** written in C for Linux systems.  
It captures Ethernet frames and prints basic packet details such as size and EtherType.  

This project demonstrates **low-level systems programming, Linux networking, and raw socket APIs**.

---

## Features
- Captures all incoming and outgoing packets using `AF_PACKET` sockets  
- Prints packet size and Ethernet frame header (EtherType)  
- Optional interface binding (e.g., `eth0`, `wlan0`)  
- Minimal, portable C code for Linux environments  

---

## Build Instructions

### Prerequisites
- CMake (>= 3.16)
- GCC or Clang (Linux only)
- Root privileges (or `CAP_NET_RAW`) to open raw sockets

### Steps
```bash
# Clone this repo
git clone https://github.com/Anish07/packet-sniffer.git
cd packet-sniffer

# Configure and build
cmake -S . -B build
cmake --build build -j
