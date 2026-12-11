#ifndef WAV_HPP
#define WAV_HPP

#include <cstdint>
#include <string>
#include <vector>

constexpr uint32_t SAMPLE_RATE = 44100;

bool writeWav(const std::string& path, const std::vector<int16_t>& samples);

#endif