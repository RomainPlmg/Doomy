#pragma once

#include <array>
#include <cstdint>
#include <span>

#include "Doomy/Core/Error.hpp"

namespace Doomy::Wad {

Core::Result<uint32_t> ReadU32(std::span<const uint8_t> data, size_t offset);
Core::Result<int32_t> ReadI32(std::span<const uint8_t> data, size_t offset);
Core::Result<uint16_t> ReadU16(std::span<const uint8_t> data, size_t offset);
Core::Result<int16_t> ReadI16(std::span<const uint8_t> data, size_t offset);
Core::Result<std::array<char, 8>> ReadArray8(std::span<const uint8_t> data, size_t offset);

}  // namespace Doomy::Wad