#include "Doomy/Wad/WadDirectory.hpp"

#include <format>

#include "Doomy/Wad/Reader.hpp"
#include "Doomy/Wad/WadFile.hpp"
#include "WadError.hpp"

namespace Doomy::Wad {

static std::string NameToString(std::span<const char> raw) {
    size_t len = 0;
    while (len < raw.size() && raw[len] != '\0') ++len;
    return std::string(raw.data(), len);
}

std::string WadDirEntry::ToString() const {
    return std::format("WadDirEntry: {:<8} | Position: 0x{:08X} | Size: {:>5} Bytes", NameToString(name), filePos, size);
}

WadDirectory::WadDirectory(const WadFile& file) {
    m_Entries.reserve(file.GetNbLumps());

    for (uint32_t l = 0; l < file.GetNbLumps(); ++l) {
        const uint32_t offset = file.GetInfoTableOfs() + l * 16u;

        WadDirEntry entry{};
        entry.filePos = ReadU32(file.GetData(), offset);
        entry.size = ReadU32(file.GetData(), offset + 4);
        entry.name = ReadArray8(file.GetData(), offset + 8);

        m_Entries.push_back(entry);
    }
}

Core::Result<const WadDirEntry> WadDirectory::Find(std::string_view name) const {
    for (auto it = m_Entries.rbegin(); it != m_Entries.rend(); it++) {
        if (NameToString(it->name) == name) {
            return *it;
        }
    }

    return Core::Unexpected{WadError(std::format("Entry '{}' not found", name))};
}

Core::Result<size_t> WadDirectory::GetIndex(std::string_view name) const {
    for (size_t i = m_Entries.size() - 1; i >= 0; i--) {
        if (NameToString(m_Entries[i].name) == name) return i;
    }

    return Core::Unexpected{WadError(std::format("Entry '{}' not found", name))};
}

}  // namespace Doomy::Wad