#include <cmath>
#include <exception>
#include <iostream>
#include <string>
#include <vector>

#include "wav.hpp"

int main(int argc, char* argv[]) {
    if (argc != 4) {
        std::cerr << "Usage: " << argv[0] << " frequency_hz seconds out.wav\n";
        return 1;
    }

    double frequency = 0.0;
    double seconds = 0.0;
    try {
        frequency = std::stod(argv[1]);
        seconds = std::stod(argv[2]);
    } catch (const std::exception&) {
        std::cerr << "Frequency and seconds must be numbers\n";
        return 1;
    }

    if (frequency <= 0 || frequency >= SAMPLE_RATE / 2.0) {
        std::cerr << "Frequency must be between 0 and " << SAMPLE_RATE / 2 << " Hz\n";
        return 1;
    }
    if (seconds <= 0 || seconds > 60) {
        std::cerr << "Seconds must be between 0 and 60\n";
        return 1;
    }

    const double pi = 3.14159265358979323846;
    const double amplitude = 0.5 * 32767.0;
    const size_t count = static_cast<size_t>(seconds * SAMPLE_RATE);
    const size_t fade = SAMPLE_RATE / 100;

    std::vector<int16_t> samples(count);
    for (size_t i = 0; i < count; i++) {
        double t = static_cast<double>(i) / SAMPLE_RATE;
        double value = amplitude * std::sin(2.0 * pi * frequency * t);

        if (i < fade) value *= static_cast<double>(i) / fade;
        if (count - i <= fade) value *= static_cast<double>(count - i) / fade;

        samples[i] = static_cast<int16_t>(value);
    }

    if (!writeWav(argv[3], samples)) {
        std::cerr << "Could not write '" << argv[3] << "'\n";
        return 1;
    }
    std::cout << "Wrote " << argv[3] << " (" << frequency << " Hz, " << seconds << " s)\n";
    return 0;
}