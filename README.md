NS-3 WiFi Network Simulation

This project simulates a wireless ad-hoc network using NS-3 to evaluate performance under different node densities.

---

Overview

- Simulates WiFi ad-hoc network using IEEE 802.11b
- Node count ranges from 2 to 30
- Node 0 acts as UDP server, others act as clients
- Uses FlowMonitor to collect performance metrics

---

Metrics Collected

- Throughput (Mbps)
- Packet Delivery Ratio (PDR)
- Average Delay
- Packet Loss / Drop Rate
- Collision Rate (estimated)

---

Requirements

- NS-3 (version 3.x recommended)
- C++ compiler (GCC or Clang)
- Linux environment recommended

---

Run

./waf --run scratch/simulation

or

./ns3 run scratch/simulation

---

Files

- simulation.cc: main NS-3 simulation code
- report.pdf: lab report

---

Note

This is a university lab project for studying wireless network behavior and performance analysis using NS-3.