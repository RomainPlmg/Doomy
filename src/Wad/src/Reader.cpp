#include "Doomy/Wad/Reader.hpp"

#include "Doomy/Core/Error.hpp"
#include "WadError.hpp"

namespace Doomy::Wad {

Core::Result<uint32_t> ReadU32(std::span<const uint8_t> data, size_t offset) {
    if (offset + sizeof(uint32_t) > data.size()) {
        return Core::Unexpected{WadError("ReadU32: Offset out of bounds!")};
    }

    return static_cast<uint32_t>(data[offset])               // Byte 1
           | static_cast<uint32_t>(data[offset + 1]) << 8    // Byte 2
           | static_cast<uint32_t>(data[offset + 2]) << 16   // Byte 3
           | static_cast<uint32_t>(data[offset + 3]) << 24;  // Byte 4
}

Core::Result<int32_t> ReadI32(std::span<const uint8_t> data, size_t offset) {
    auto ret = ReadU32(data, offset);
    if (!ret) {
        return Core::Unexpected{ret.error()};
    }
    return static_cast<int32_t>(ret.value());
}

Core::Result<uint16_t> ReadU16(std::span<const uint8_t> data, size_t offset) {
    if (offset + sizeof(uint16_t) > data.size()) {
        return Core::Unexpected{WadError("ReadU16: Offset out of bounds!")};
    }

    return static_cast<uint16_t>(static_cast<uint32_t>(data[offset])               // Byte 1
                                 | static_cast<uint32_t>(data[offset + 1]) << 8);  // Byte 2
}

Core::Result<int16_t> ReadI16(std::span<const uint8_t> data, size_t offset) {
    auto ret = ReadU16(data, offset);
    if (!ret) {
        return Core::Unexpected{ret.error()};
    }
    return static_cast<int16_t>(ret.value());
}

Core::Result<std::array<char, 8>> ReadArray8(std::span<const uint8_t> data, size_t offset) {
    if (offset + 8 > data.size()) {
        return Core::Unexpected{WadError("ReadArray8: Offset out of bounds!")};
    }

    std::array<char, 8> name{};
    for (size_t i = 0; i < 8; ++i) {
        name[i] = static_cast<char>(data[offset + i]);
    }

    return name;
}

}  // namespace Doomy::Wad