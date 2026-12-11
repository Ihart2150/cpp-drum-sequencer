#include "wav.hpp"
#include <fstream>

static void writeU16(std::ofstream& f, uint16_t v) {
    f.put(static_cast<char>(v & 0xFF));
    f.put(static_cast<char>(v >> 8));
}

static void writeU32(std::ofstream& f, uint32_t v) {
    writeU16(f, v & 0xFFFF);
    writeU16(f, v >> 16);
}

bool writeWav(const std::string& path, const std::vector<int16_t>& samples) {
    std::ofstream f(path, std::ios::binary);
    if (!f) return false;

    uint32_t dataBytes = static_cast<uint32_t>(samples.size()) * 2;
    f.write("RIFF", 4);
    writeU32(f, 36 + dataBytes);
    f.write("WAVE", 4);
    f.write("fmt ", 4);
    writeU32(f, 16);
    writeU16(f, 1);
    writeU16(f, 1);
    writeU32(f, SAMPLE_RATE);
    writeU32(f, SAMPLE_RATE * 2);
    writeU16(f, 2);
    writeU16(f, 16);
    f.write("data", 4);
    writeU32(f, dataBytes);

    for (int16_t s : samples) {
        writeU16(f, static_cast<uint16_t>(s));
    }
    return true;
}