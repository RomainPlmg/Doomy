#include "Doomy/Wad/Reader.hpp"

#include "Doomy/Core/Exception.hpp"

namespace Doomy::Wad {

uint32_t ReadU32(std::span<const uint8_t> data, size_t offset) {
    if (offset + sizeof(uint32_t) > data.size()) {
        throw Core::OutOfRange("ReadU32: Offset out of bounds!");
    }

    return static_cast<uint32_t>(data[offset])               // Byte 1
           | static_cast<uint32_t>(data[offset + 1]) << 8    // Byte 2
           | static_cast<uint32_t>(data[offset + 2]) << 16   // Byte 3
           | static_cast<uint32_t>(data[offset + 3]) << 24;  // Byte 4
}

int32_t ReadI32(std::span<const uint8_t> data, size_t offset) { return static_cast<int32_t>(ReadU32(data, offset)); }

uint16_t ReadU16(std::span<const uint8_t> data, size_t offset) {
    if (offset + sizeof(uint16_t) > data.size()) {
        throw Core::OutOfRange("ReadU16: Offset out of bounds!");
    }

    return static_cast<uint16_t>(static_cast<uint32_t>(data[offset])               // Byte 1
                                 | static_cast<uint32_t>(data[offset + 1]) << 8);  // Byte 2
}

int16_t ReadI16(std::span<const uint8_t> data, size_t offset) { return static_cast<int16_t>(ReadU16(data, offset)); }

std::array<char, 8> ReadArray8(std::span<const uint8_t> data, size_t offset) {
    if (offset + 8 > data.size()) {
        throw Core::OutOfRange("ReadArray8: Offset out of bounds!");
    }

    std::array<char, 8> name{};
    for (size_t i = 0; i < 8; ++i) {
        name[i] = static_cast<char>(data[offset + i]);
    }

    return name;
}

}  // namespace Doomy::Wad