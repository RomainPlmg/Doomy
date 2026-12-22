#pragma once

#include <array>
#include <cstdint>
#include <span>

namespace Doomy::Wad {

uint32_t ReadU32(std::span<const uint8_t> data, size_t offset);
int32_t ReadI32(std::span<const uint8_t> data, size_t offset);
uint16_t ReadU16(std::span<const uint8_t> data, size_t offset);
int16_t ReadI16(std::span<const uint8_t> data, size_t offset);
std::array<char, 8> ReadArray8(std::span<const uint8_t> data, size_t offset);

}  // namespace Doomy::Wad