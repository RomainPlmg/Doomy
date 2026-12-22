#pragma once

#include <memory>

namespace Doomy::Core {

template <typename T, typename Deleter = std::default_delete<T>>
using Scope = std::unique_ptr<T, Deleter>;

template <typename T, typename... Args>
constexpr Scope<T> CreateScope(Args&&... args) {
    return std::make_unique<T>(std::forward<Args>(args)...);
}

template <typename T>
using Ref = std::shared_ptr<T>;

template <typename T, typename... Args>
constexpr Ref<T> CreateRef(Args&&... args) {
    return std::make_shared<T>(std::forward<Args>(args)...);
}

}  // namespace Doomy::Core