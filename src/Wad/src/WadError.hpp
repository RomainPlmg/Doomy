#pragma once

#include <format>
#include <string_view>

#include "Doomy/Core/Error.hpp"

namespace Doomy::Wad {

inline Core::Error WadError(std::string_view what) {
    return {
        .code = Core::ErrorCode::Wad,
        .msg = std::format("[WadError] -> {}", what),
    };
}

}  // namespace Doomy::Wad