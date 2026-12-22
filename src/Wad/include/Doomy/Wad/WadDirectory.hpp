#pragma once

#include <array>
#include <cstdint>
#include <string_view>
#include <span>
#include <vector>

#include "Doomy/Core/Error.hpp"

namespace Doomy::Wad {

class WadFile;

struct WadDirEntry {
    uint32_t filePos = 0;
    uint32_t size = 0;
    std::array<char, 8> name;

    std::string ToString() const;
};

class WadDirectory {
   public:
    WadDirectory(const WadFile& file);

    Core::Result<const WadDirEntry> Find(std::string_view name) const;
    Core::Result<size_t> GetIndex(std::string_view name) const;

    std::span<const WadDirEntry> GetEntries() const { return m_Entries; }

   private:
    std::vector<WadDirEntry> m_Entries;
};

}  // namespace Doomy::Wad