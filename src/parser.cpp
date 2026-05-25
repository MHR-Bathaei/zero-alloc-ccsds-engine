#include <iostream>
#include <fstream>
#include <cstdint>
#include <array>
#include <chrono>

// Formatted structure to hold our extracted data
struct CCSDSHeader {
    uint8_t  version;
    uint8_t  type;
    uint8_t  secHdrFlag;
    uint16_t apid;
    uint8_t  seqFlags;
    uint16_t seqCount;
    uint16_t packetLength;
};

// ZERO-ALLOCATION: Statically allocate the maximum possible payload size (64KB) on the stack.
// This prevents memory fragmentation and heap-allocation overhead during the runtime loop.
constexpr size_t MAX_PAYLOAD_SIZE = 65536;
std::array<uint8_t, MAX_PAYLOAD_SIZE> payloadBuffer;

// Bitwise extraction engine
void parseCCSDSHeader(const uint8_t* rawBytes, CCSDSHeader& header) {
    // Word 1 (Bytes 0 & 1): Combine, then mask out Version, Type, and APID
    uint16_t word1 = (rawBytes[0] << 8) | rawBytes[1];
    header.version    = (word1 >> 13) & 0x07;
    header.type       = (word1 >> 12) & 0x01;
    header.secHdrFlag = (word1 >> 11) & 0x01;
    header.apid       = word1 & 0x07FF;

    // Word 2 (Bytes 2 & 3): Combine, then mask out Sequence Flags and Count
    uint16_t word2 = (rawBytes[2] << 8) | rawBytes[3];
    header.seqFlags = (word2 >> 14) & 0x03;
    header.seqCount = word2 & 0x3FFF;

    // Word 3 (Bytes 4 & 5): Packet Length
    uint16_t word3 = (rawBytes[4] << 8) | rawBytes[5];
    header.packetLength = word3;
}

int main() {
    std::string inputPath = "data/telemetry_stream.bin";
    std::ifstream inFile(inputPath, std::ios::binary);

    if (!inFile.is_open()) {
        std::cerr << "Fatal Error: Cannot locate telemetry stream at " << inputPath << std::endl;
        return 1;
    }

    std::cout << "🚀 Initiating Zero-Allocation CCSDS Parser..." << std::endl;

    uint8_t headerBuffer[6];
    CCSDSHeader currentHeader;
    int processedPackets = 0;
    int targetApidCount = 0;

    // Start performance timer
    auto startTime = std::chrono::high_resolution_clock::now();

    // The core ingestion loop
    while (inFile.read(reinterpret_cast<char*>(headerBuffer), 6)) {
        parseCCSDSHeader(headerBuffer, currentHeader);
        
        // According to CCSDS standard, actual payload size is (packetLength + 1)
        size_t actualPayloadBytes = currentHeader.packetLength + 1;

        // Read the payload directly into our pre-allocated static buffer
        inFile.read(reinterpret_cast<char*>(payloadBuffer.data()), actualPayloadBytes);

        if (currentHeader.apid == 104) {
            targetApidCount++;
        }
        processedPackets++;
    }

    // Stop performance timer
    auto endTime = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double, std::milli> latency = endTime - startTime;

    std::cout << "✅ Ingestion Complete." << std::endl;
    std::cout << "-----------------------------------" << std::endl;
    std::cout << "Total Packets Parsed : " << processedPackets << std::endl;
    std::cout << "Science APID (104)   : " << targetApidCount << std::endl;
    std::cout << "Total Loop Latency   : " << latency.count() << " ms" << std::endl;
    std::cout << "-----------------------------------" << std::endl;

    inFile.close();
    return 0;
}