#include <iostream>
#include <fstream>
#include <cstdint>
#include <array>
#include <chrono>
#include <cstring>

struct CCSDSHeader {
    uint8_t  version;
    uint8_t  type;
    uint8_t  secHdrFlag;
    uint16_t apid;
    uint8_t  seqFlags;
    uint16_t seqCount;
    uint16_t packetLength;
};

struct SciencePayload {
    float velocityX;
    float velocityY;
    float velocityZ;
    float coreTemp;
};

constexpr size_t MAX_PAYLOAD_SIZE = 65536;
std::array<uint8_t, MAX_PAYLOAD_SIZE> payloadBuffer;

void parseCCSDSHeader(const uint8_t* rawBytes, CCSDSHeader& header) {
    uint16_t word1 = (rawBytes[0] << 8) | rawBytes[1];
    header.version    = (word1 >> 13) & 0x07;
    header.type       = (word1 >> 12) & 0x01;
    header.secHdrFlag = (word1 >> 11) & 0x01;
    header.apid       = word1 & 0x07FF;

    uint16_t word2 = (rawBytes[2] << 8) | rawBytes[3];
    header.seqFlags = (word2 >> 14) & 0x03;
    header.seqCount = word2 & 0x3FFF;

    uint16_t word3 = (rawBytes[4] << 8) | rawBytes[5];
    header.packetLength = word3;
}

void parseSciencePayload(const uint8_t* payloadBytes, SciencePayload& payload) {
    std::memcpy(&payload.velocityX, payloadBytes, sizeof(float));
    std::memcpy(&payload.velocityY, payloadBytes + 4, sizeof(float));
    std::memcpy(&payload.velocityZ, payloadBytes + 8, sizeof(float));
    std::memcpy(&payload.coreTemp, payloadBytes + 12, sizeof(float));
}

int main() {
    std::string inputPath = "data/telemetry_stream.bin";
    std::ifstream inFile(inputPath, std::ios::binary);

    if (!inFile.is_open()) {
        std::cerr << "Fatal Error: Cannot locate telemetry stream." << std::endl;
        return 1;
    }

    std::cout << "====================================================" << std::endl;
    std::cout << "🛰️ CRITICAL CORE: CCSDS REAL-TIME DEMULTIPLEXER" << std::endl;
    std::cout << "====================================================" << std::endl;

    uint8_t headerBuffer[6];
    CCSDSHeader currentHeader;
    SciencePayload currentPayload;
    
    int processedPackets = 0;
    double totalTemperature = 0.0;
    float maxVelocityX = 0.0f;

    auto startTime = std::chrono::high_resolution_clock::now();

    while (inFile.read(reinterpret_cast<char*>(headerBuffer), 6)) {
        parseCCSDSHeader(headerBuffer, currentHeader);
        size_t actualPayloadBytes = currentHeader.packetLength + 1;
        inFile.read(reinterpret_cast<char*>(payloadBuffer.data()), actualPayloadBytes);

        if (currentHeader.apid == 104) {
            parseSciencePayload(payloadBuffer.data(), currentPayload);
            totalTemperature += currentPayload.coreTemp;
            if (currentPayload.velocityX > maxVelocityX) {
                maxVelocityX = currentPayload.velocityX;
            }
        }
        processedPackets++;
    }

    auto endTime = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double, std::milli> latency = endTime - startTime;

    std::cout << "✅ Ingestion Pipeline Terminated Successfully." << std::endl;
    std::cout << "Execution Metrics:" << std::endl;
    std::cout << "  - Packets Decoded       : " << processedPackets << std::endl;
    std::cout << "  - Peak Telemetry Vector : " << maxVelocityX << " m/s" << std::endl;
    std::cout << "  - Mean Engine Gradient  : " << (totalTemperature / processedPackets) << " °C" << std::endl;
    std::cout << "  - Pipeline Latency      : " << latency.count() << " ms" << std::endl;
    std::cout << "====================================================" << std::endl;

    inFile.close();
    return 0;
}