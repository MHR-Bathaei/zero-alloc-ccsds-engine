#include <iostream>
#include <fstream>
#include <vector>
#include <cstdint>

// Constants for our simulated satellite
constexpr uint16_t APID_SCIENCE = 104; // Application Process ID for our sensor payload
constexpr uint16_t PACKET_LENGTH = 15; // CCSDS length is (Total Bytes in Payload - 1)
constexpr int NUM_PACKETS = 50000;     // Generating 50,000 packets for the stress test

int main() {
    std::string outputPath = "data/telemetry_stream.bin";
    std::ofstream outFile(outputPath, std::ios::binary);

    if (!outFile.is_open()) {
        std::cerr << "Fatal Error: Cannot open data stream for writing." << std::endl;
        return 1;
    }

    std::cout << "🛰️ Establishing mock satellite downlink..." << std::endl;

    for (uint16_t seqCount = 0; seqCount < NUM_PACKETS; ++seqCount) {
        // --- 1. PACKING THE 6-BYTE CCSDS PRIMARY HEADER ---
        
        // Word 1: Version (3 bits) | Type (1 bit) | SecHdrFlag (1 bit) | APID (11 bits)
        uint16_t word1 = (0 << 13) | (0 << 12) | (0 << 11) | (APID_SCIENCE & 0x07FF);
        
        // Word 2: Sequence Flags (2 bits) | Sequence Count (14 bits)
        // '3' means unsegmented data (standalone packet)
        uint16_t word2 = (3 << 14) | (seqCount & 0x3FFF);
        
        // Word 3: Packet Data Length (16 bits)
        uint16_t word3 = PACKET_LENGTH;

        // Big-Endian network byte order conversion (Simulating space-to-earth transmission)
        uint8_t header[6];
        header[0] = (word1 >> 8) & 0xFF; header[1] = word1 & 0xFF;
        header[2] = (word2 >> 8) & 0xFF; header[3] = word2 & 0xFF;
        header[4] = (word3 >> 8) & 0xFF; header[5] = word3 & 0xFF;

        outFile.write(reinterpret_cast<char*>(header), sizeof(header));

        // --- 2. GENERATING THE PAYLOAD (16 Bytes) ---
        // Simulating orbital physics data: X, Y, Z velocities + 1 Thermal Sensor
        float velocityX = 7660.5f + (seqCount * 0.01f);
        float velocityY = 20.1f;
        float velocityZ = -105.2f;
        float coreTemp  = 85.5f + (seqCount % 10); // Temperature fluctuates

        outFile.write(reinterpret_cast<char*>(&velocityX), sizeof(float));
        outFile.write(reinterpret_cast<char*>(&velocityY), sizeof(float));
        outFile.write(reinterpret_cast<char*>(&velocityZ), sizeof(float));
        outFile.write(reinterpret_cast<char*>(&coreTemp), sizeof(float));
    }

    outFile.close();
    std::cout << "✅ Downlink complete. Generated 50,000 packets -> " << outputPath << std::endl;

    return 0;
}