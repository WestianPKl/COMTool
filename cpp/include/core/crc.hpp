#pragma once

#include <vector>
#include <cstdint>

template<typename T>
T calculate_crc(const std::vector<uint8_t> &data)
{
    // Simple CRC calculation
    T crc_temp = 0;
    for (const auto &byte : data)
    {
        for (int i = 0; i < 8; ++i)
        {
            crc_temp ^= (byte >> i) & 1;
        }
    }

    return crc_temp;
}
