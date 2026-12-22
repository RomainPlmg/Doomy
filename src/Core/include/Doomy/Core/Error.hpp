#pragma once

#include <cstdint>
#include <expected>
#include <string>

namespace Doomy::Core {

enum class ErrorCode : uint8_t {
    Unknown,
    Core,
    Wad,
};

struct Error {
    ErrorCode code = ErrorCode::Unknown;
    std::string msg;
};
using Unexpected = std::unexpected<Error>;

template <typename T>
using Result = std::expected<T, Error>;

}  // namespace Doomy::Core