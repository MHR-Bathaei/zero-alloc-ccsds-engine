# High-Throughput CCSDS Space Telemetry Ingestion Engine

An ultra-low latency, zero-allocation native C++17 demultiplexer designed for real-time parsing of Consultative Committee for Space Data Systems (CCSDS) Space Packet Protocol streams. Bypassing virtual runtimes and dynamic memory allocations, this engine achieves deterministic sub-two-millisecond ingestion loops optimized for radiation-hardened flight computers and low-power aerospace hardware.

---

## 🔬 Core Academic Abstract
In modern aerospace telemetry architectures, processing downlinked packet data with absolute deterministic latency is vital for flight stability and payload monitoring. This project demonstrates a framework-free approach to byte-level parsing of telemetry streams. By implementing strict zero-allocation stack constraints and safe bitwise demultiplexing routines, the architecture mitigates memory fragmentation risk and undefined compiler behaviors. Empirical testing yields a processing throughput exceeding 30+ million packets per second under standard configurations.

## 🛠️ Architectural Implementation Specifications

### 1. Bitwise Demultiplexing Routing Matrix
Header extraction utilizes direct bitwise shifts and masking routines to parse raw binary network-byte-order packet envelopes without copying structures prematurely.

```text
+-----------------------------------------------------------------------+
|                      6-Byte CCSDS Primary Header                      |
+-----------------------------------+-----------------------------------+
|  Word 1: Version/Type/APID (16b)  |  Word 2: Sequence Control (16b)   |
+-----------------------------------+-----------------------------------+
|                   Word 3: Packet Data Length (16b)                    |
+-----------------------------------------------------------------------+
```

### 2. Strict Memory Model
* **Zero-Heap Allocations:** Bypasses `new`, `malloc`, and resizing containers within the execution loops to ensure consistent processing deadlines.
* **Strict Aliasing Compliance:** Implements type-safe payload byte mappings utilizing memory block transfers (`std::memcpy`) instead of explicit pointer conversions.

## 📊 Empirical Evaluation Performance Metrics

Tests executed on a modern host machine utilizing a 50,000 synthetic standalone packet stream containing active orbital physics coordinate arrays and thermal gradient variables.

| Performance Metric | Experimental Evaluation Result |
| :--- | :--- |
| **Dataset Ingest Volume** | 50,000 Standalone Telemetry Packets |
| **Maximum Calculated Flux Velocity** | 8160.49 m/s |
| **System Loop Execution Latency** | **1.34 ms** |
| **Computed Memory Footprint** | Static Stack Allocations Only |

---

## 🚀 Native Deployment Guide

### System Requirements
* A compliant C++17 compiler (GCC, Clang, or MSVC)
* CMake 3.15 or higher

### Local Compiling Workflow
```bash
# 1. Generate local build tree files
cmake -B build

# 2. Compile targeted release binaries
cmake --build build

# 3. Initialize simulated satellite stream
./build/satellite_generator

# 4. Ingest and demultiplex live binary data
./build/ccsd_core
Note: This engineering model is compiled as part of an active academic research exploration track focusing on predictable flight software design parameters.
