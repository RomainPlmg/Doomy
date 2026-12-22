#pragma once

#include <cstdint>
#include <filesystem>
#include <span>
#include <vector>

#include "Doomy/Core/Error.hpp"
#include "Doomy/Core/Types.hpp"

namespace Doomy::Wad {

struct WadDirEntry;

class WadFile {
   public:
    static Core::Result<Core::Scope<WadFile>> Open(const std::filesystem::path& path);

    std::span<const uint8_t> ReadLump(const WadDirEntry& entry) const;

    [[nodiscard]] std::span<const uint8_t> GetData() const noexcept { return m_Data; }
    [[nodiscard]] uint32_t GetNbLumps() const noexcept { return m_NbLumps; }
    [[nodiscard]] uint32_t GetInfoTableOff() const noexcept { return m_InfoTableOff; }

   private:
    WadFile(std::vector<uint8_t> data, uint32_t nbLumps, uint32_t infoTableOff);

    std::vector<uint8_t> m_Data{};
    uint32_t m_NbLumps = 0;
    uint32_t m_InfoTableOff = 0;
};

}  // namespace Doomy::Wad