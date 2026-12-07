#include "FileValidator.h"
#include <fstream>
#include <sstream>
#include <iomanip>

uint32_t FileValidator::calculateCRC32(const std::string& data) {
    uint32_t crc = 0xFFFFFFFFu;
    for (unsigned char byte : data) {
        crc ^= byte;
        for (int bit = 0; bit < 8; ++bit) {
            if (crc & 1u) {
                crc = (crc >> 1) ^ 0xEDB88320u;
            }
            else {
                crc >>= 1;
            }
        }
    }
    return ~crc;
}

bool FileValidator::validateSignature(std::istream& is) {
    std::string line;
    if (!std::getline(is, line)) return false;
    if (!line.empty() && line.back() == '\r') line.pop_back();
    return line == EXPECTED_SIGNATURE;
}

bool FileValidator::validateVersion(std::istream& is) {
    std::string line;
    if (!std::getline(is, line)) return false;
    if (!line.empty() && line.back() == '\r') line.pop_back();
    try {
        size_t pos = 0;
        int ver = std::stoi(line, &pos);
        return pos == line.size() && ver == EXPECTED_VERSION;
    }
    catch (...) {
        return false;
    }
}

bool FileValidator::validateChecksum(std::istream& is) {
    std::string crc_line;
    if (!std::getline(is, crc_line)) return false;
    if (!crc_line.empty() && crc_line.back() == '\r') crc_line.pop_back();

    uint32_t expected_crc = 0;
    try {
        size_t pos = 0;
        expected_crc = static_cast<uint32_t>(std::stoul(crc_line, &pos, 16));
        if (pos != crc_line.size() || crc_line.empty()) return false;
    }
    catch (...) {
        return false;
    }

    std::ostringstream buffer;
    buffer << is.rdbuf();
    std::string body = buffer.str();
    if (body.empty()) return false;

    uint32_t actual_crc = calculateCRC32(body);
    return actual_crc == expected_crc;
}

bool FileValidator::validate(const std::string& filename) {
    std::ifstream file(filename, std::ios::in | std::ios::binary);
    if (!file.is_open()) return false;

    if (!validateSignature(file)) return false;
    if (!validateVersion(file)) return false;
    if (!validateChecksum(file)) return false;

    return true;
}
