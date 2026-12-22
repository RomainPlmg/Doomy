#pragma once

#include <cstdint>
#include <format>
#include <string_view>
#include <utility>

namespace Doomy::Core::Log {

enum class Level : uint8_t {
    Trace,
    Debug,
    Info,
    Warn,
    Err,
    Fatal,
};

void Init();
void Shutdown();
void SetLevel(Level lvl);
Level GetLevel() noexcept;

void Write(Level lvl, std::string_view msg) noexcept;

template <typename... Args>
void Logf(const Level lvl, std::format_string<Args...> fmt, Args&&... args) {
    if (lvl < GetLevel()) {
        return;
    }
    Write(lvl, std::format(fmt, std::forward<Args>(args)...));
}

}  // namespace Doomy::Core::Log

#define DOOMY_LOG_TRACE(...) ::Doomy::Core::Log::Logf(::Doomy::Core::Log::Level::Trace, __VA_ARGS__)
#define DOOMY_LOG_DEBUG(...) ::Doomy::Core::Log::Logf(::Doomy::Core::Log::Level::Debug, __VA_ARGS__)
#define DOOMY_LOG_INFO(...) ::Doomy::Core::Log::Logf(::Doomy::Core::Log::Level::Info, __VA_ARGS__)
#define DOOMY_LOG_WARN(...) ::Doomy::Core::Log::Logf(::Doomy::Core::Log::Level::Warn, __VA_ARGS__)
#define DOOMY_LOG_ERROR(...) ::Doomy::Core::Log::Logf(::Doomy::Core::Log::Level::Err, __VA_ARGS__)
#define DOOMY_LOG_FATAL(...) ::Doomy::Core::Log::Logf(::Doomy::Core::Log::Level::Fatal, __VA_ARGS__)

#ifdef DOOMY_LOG_STRIP_TRACE
#undef DOOMY_LOG_TRACE
#define DOOMY_LOG_TRACE(...) ((void)0)
#endif